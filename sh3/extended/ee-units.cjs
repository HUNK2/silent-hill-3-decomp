// Multipart EE-GCC builds have a separate compiler section for each
// inventoried body. Keep a strict one-to-one mapping and compare all of
// them through the existing unit linker, including branch delay slots.
const assert=require('node:assert/strict')
const fs=require('node:fs')
const {linkUnit}=require('./unit-link.cjs')
const {sha,fromImage,hex}=require('./inventory.cjs')
const {linkerSHA256}=require('./mips-link.cjs')
function prepare(object){
  const u=i=>object.readUInt32LE(i),h=i=>object.readUInt16LE(i)
  assert.equal(object.subarray(0,6).toString('hex'),'7f454c460101')
  assert(h(16)===1&&h(18)===8&&h(46)===40)
  const list=Array.from({length:h(48)},(_,n)=>{
    const p=u(32)+n*40
    const v={n,p,type:u(p+4),flags:u(p+8),off:u(p+16),size:u(p+20),link:u(p+24),info:u(p+28),stride:u(p+36)}
    assert(v.type===8||v.off+v.size<=object.length)
    return v
  })
  function name(strings,pos){
    const a=strings.off+pos,b=object.indexOf(0,a)
    assert(strings.type===3&&a<=b&&b<strings.off+strings.size)
    return object.toString('ascii',a,b)
  }
  for(const x of list)x.name=name(list[h(50)],u(x.p))
  const tables=list.filter(x=>x.type===2)
  assert.equal(tables.length,1)
  const tab=tables[0],empty=list.find(x=>x.name==='.text')
  assert(empty&&empty.size===0&&tab.stride===16&&tab.size%16===0)
  const symbols=Array.from({length:tab.size/16},(_,n)=>{
    const p=tab.off+16*n
    return {name:name(list[tab.link],u(p)),value:u(p+4),size:u(p+8),attr:object[p+12],index:h(p+14)}
  })
  const n=symbols.findIndex(x=>x.attr>=16)
  assert(n>0&&symbols.slice(n).every(x=>x.attr>=16))
  const fixed=Buffer.from(object)
  if(n!==tab.info){
    const extra=symbols.slice(tab.info,n)
    assert.deepEqual(extra.map(x=>x.name),['gcc2_compiled.','__gnu_compiled_c'])
    assert(extra.every(x=>x.index===empty.n&&!x.attr&&!x.value&&!x.size))
    fixed.writeUInt32LE(n,tab.p+28)
  }
  for(const x of list){
    if(x.size&&x.flags&4)assert.match(x.name,/^\.text\.FUN_[0-9a-f]{8}$/)
    if(x.type!==4)continue
    assert.equal(x.size,0,'Unsupported nonempty RELA')
    assert(x.link===tab.n&&x.name==='.rela'+list[x.info].name)
    assert(list.some(t=>t.type===9&&t.link===tab.n&&t.info===x.info&&t.size))
    fixed.writeUInt32LE(0,x.p+4)
  }
  // Only the two kinds of section-header metadata above can differ.
  for(const x of list)if(x.size&&x.type!==8){
    assert.deepEqual(fixed.subarray(x.off,x.off+x.size),object.subarray(x.off,x.off+x.size))
  }
  return fixed
}
function expected(j){
  assert(j.unitOnly&&j.sections.length>1)
  assert(j.sections.some(p=>p.addr===j.addr))
  let end=0,owned=0
  for(const p of j.sections){
    assert(p.addr>=end&&p.id===hex(p.addr)&&p.ref.length>0&&p.ref.length%4===0)
    assert.deepEqual(p.ref,fromImage(j.image,p.addr,p.ref.length))
    end=p.addr+p.ref.length
    owned+=p.body
  }
  assert.equal(owned,j.bytes)
  return j.sections
}
function compare(dir,object,j,source,diffPath,withContext){
  const original=withContext||expected(j)
  assert(!/SH3_RODATA/.test(source.toString())&&(withContext||!/SH3_CONTEXT/.test(source.toString())),'Only the inventoried functions are supported here')
  const {linkage,parts,tables}=linkUnit(dir,prepare(object),j,original,source)
  assert(!tables.length)
  assert.equal(parts.length,original.length)
  const lines=['address   expected  actual    target instruction']
  let differences=0,spanBytes=0
  const word=(buf,i)=>i+4>buf.length?'--------':hex(buf.readUInt32LE(i))
  for(const [k,p] of original.entries()){
    const a=parts[k]
    assert.equal(a.address,p.addr)
    assert.equal(a.id,p.id)
    if(!p.context)spanBytes+=p.ref.length
    lines.push('FUN_'+p.id+(p.context?' (verified context)':''))
    for(let i=0;i<Math.max(a.code.length,p.ref.length);i+=4){
      const addr=p.addr+i,v=word(p.ref,i),c=word(a.code,i)
      if(v!==c)differences++
      lines.push(hex(addr)+'  '+v+'  '+c+(v===c?'   ':' * ')+(!p.context&&i<p.ref.length?j.ops[(addr-j.lo)/4]:''))
    }
  }
  if(diffPath)fs.writeFileSync(diffPath,lines.join('\n')+'\n')
  const code=Buffer.concat(parts.filter((_,k)=>!original[k].context).map(a=>a.code))
  const exact=parts.every((a,k)=>a.code.equals(original[k].ref))
  return {spanBytes,compiledBytes:code.length,text:sha(code),linkage,differences,exact}
}
function verify(j,r,withContext){
  const list=withContext||expected(j)
  const ref=Buffer.concat(list.filter(p=>!p.context).map(p=>p.ref))
  assert.equal(r.linked,'unit')
  assert.equal(r.text,sha(ref))
  assert.equal(r.spanBytes,ref.length)
  assert.equal(r.compiledBytes,ref.length)
  assert.equal(r.linkage?.linker,linkerSHA256)
  assert(!r.linkage.helper&&!r.linkage.rodata&&!r.linkage.rodataSections)
  assert.deepEqual(r.linkage.sections,list.map(p=>({id:p.id,address:p.addr,bytes:p.ref.length,sha256:sha(p.ref)})))
}
module.exports={compare,verify}
