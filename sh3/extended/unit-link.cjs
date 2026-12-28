// Link a real translation unit with multiple named functions. All executable
// bytes must correspond to a whole expected function or a proved companion.
const fs=require('node:fs')
const path=require('node:path')
const assert=require('node:assert/strict')
const {spawnSync}=require('node:child_process')
const {linkerSHA256}=require('./mips-link.cjs')
const {sha,hex}=require('./inventory.cjs')

function elf(b,type){
  const read=i=>b.readUInt32LE(i), half=i=>b.readUInt16LE(i)
  assert.equal(b.subarray(0,6).toString('hex'),'7f454c460101')
  assert(half(16)===type && half(18)===8 && half(46)===40,'Wrong ELF type, machine or section format')
  const sections=Array.from({length:half(48)},(_,n)=>{
    const h=read(32)+40*n
    const s={n,h,type:read(h+4),flags:read(h+8),addr:read(h+12),off:read(h+16),size:read(h+20),link:read(h+24),info:read(h+28),stride:read(h+36)}
    if(s.type!==8)assert(s.off+s.size<=b.length)
    s.data=b.subarray(s.off,s.off+s.size)
    return s
  })
  const names=sections[half(50)]
  function str(s,k){
    const end=s.data.indexOf(0,k)
    assert(s.type===3&&end>=k)
    return s.data.toString('ascii',k,end)
  }
  for(const s of sections)s.name=str(names,read(s.h))
  const tabs=sections.filter(x=>x.type===2)
  assert.equal(tabs.length,1)
  const table=tabs[0]
  assert(table.stride===16 && table.size%16===0)
  const symbols=Array.from({length:table.size/16},(_,idx)=>{
    const i=table.off+idx*16
    return {name:str(sections[table.link],read(i)),addr:read(i+4),size:read(i+8),type:b[i+12]&15,
      binding:b[i+12]>>>4,n:half(i+14)}
  })
  const code=sections.filter(s=>s.flags&4 && s.size)
  for(const s of code){
    const f=symbols.filter(a=>a.type===2&&a.n===s.n)
    assert(f.length===1 && f[0].size===s.size && f[0].addr===s.addr && s.size%4===0 && s.type===1,'Expected one complete function per section')
    assert.match(f[0].name,/^FUN_[\da-f]{8}$/,'Name each function FUN_XXXXXXXX with lowercase hex')
    s.fn=f[0].name
    s.id=s.fn.slice(4)
    s.operands=new Map()
  }
  const ro=sections.filter(s=>(type===1?s.name==='.rodata':/^\.sh3table_\d+$/.test(s.name))&&s.size)
  for(const s of ro){
    assert(s.type===1 && (s.flags&7)===2,'Expected a read-only data section')
    s.operands=new Map()
  }
  if(type===1)for(const s of sections){
    if((s.flags&2) && s.size && !(s.flags&4)) assert(ro.includes(s)||s.name==='.mwcats','Unexpected initialized object section '+s.name)
  }
  return {sections,code,ro,symbols,table,names,entry:read(24)}
}

function relabel(input,object){
  // Relabel duplicate .text sections in the string table. Assert that every
  // compiler-produced section, including all relocation data, is unchanged.
  let n=input.names.size
  const entries=[...input.code,...input.ro]
  const labels=entries.map(s=>Buffer.from(s.label+'\0'))
  const copy=Buffer.concat([object,input.names.data,...labels])
  copy.writeUInt32LE(object.length,input.names.h+16)
  for(const [i,s] of entries.entries()){
    copy.writeUInt32LE(n,s.h)
    n+=labels[i].length
  }
  copy.writeUInt32LE(n,input.names.h+20)
  for(const s of input.sections)if(s.type!==8&&s.size)assert(copy.subarray(s.off,s.off+s.size).equals(s.data))
  return copy
}

function linkUnit(dir,object,j,expected,source){
  const input=elf(object,1)
  assert(input.code.length>=2 || input.ro.length>=2,'Use test or test-linked for a single body')
  const ids=new Set(input.code.map(s=>s.id))
  assert.equal(input.code.length,ids.size,'Duplicate function')
  assert.equal(ids.size,expected.length,'Unexpected number of function definitions')
  assert(expected.every(p=>ids.has(p.id)) && ids.has(j.id),'Expected functions '+expected.map(p=>p.id).join(', '))
  const bindings=new Map(),imports=new Map()
  const ro=input.ro
  const tags=[...source.toString().matchAll(/\/\*\s*SH3_RODATA\s+(0x[\da-fA-F]{8})\s*\*\//g)]
  assert.equal(tags.length,ro.length,'Use one SH3_RODATA comment per .rodata section, in compiler order. Sizes '+ro.map(s=>s.size).join(', '))
  for(const s of input.code)s.label='.unit_'+s.id
  for(const [i,s] of ro.entries()){
    s.label='.sh3table_'+i
    s.address=Number(tags[i][1])
    assert(s.address%4===0&&s.address>=j.image.start&&s.address+s.size<=j.image.dataEnd)
  }
  let relocations=0
  for(const r of input.sections.filter(s=>[4,9].includes(s.type)&&s.size)){
    const to=input.sections[r.info]
    if(to.name==='.mwcats')continue
    assert(r.type===9 && r.link===input.table.n && r.stride===8 && r.size%8===0)
    assert(input.code.includes(to)||ro.includes(to),'Unsupported relocation target')
    for(let k=0;k<r.size;k+=8){
      const off=r.data.readUInt32LE(k), info=r.data.readUInt32LE(k+4)
      const kind=info&255, sym=input.symbols[info>>>8]
      assert(sym&&off%4===0&&off+4<=to.size)
      assert(!to.operands.has(off),'Duplicate relocation')
      if(ro.includes(to)){
        assert(kind===2 && input.code.some(s=>s.n===sym.n))
        to.operands.set(off,kind)
        continue
      }
      const op=to.data.readUInt32LE(off)>>>26
      if(kind===4)assert(op===2||op===3)
      else if(kind===5)assert(op===15)
      else assert.equal(kind,6)
      if(sym.name.startsWith('OVL_')){
        // Apply the same stage catalog and direct-call checks as the single
        // section linker. Never infer a destination from the reference bytes.
        assert(sym.n===0&&sym.binding===1&&!sym.addr&&!sym.size,'Expected an external stage symbol')
        const address=require('./stage-imports.cjs').resolve(j.image,sym.name,kind,to.data.readUInt32LE(off))
        bindings.set(sym.name,address)
        imports.set(to.id+':'+off,Number(address))
      }else if(sym.n===0){
        const m=/^(FUN|D)_([\da-fA-F]{8})$/.exec(sym.name)
        assert(m,'Unbound reference '+sym.name)
        const a=parseInt(m[2],16)
        if(m[1]==='FUN')assert(j.image.known.has(hex(a)),'Unknown function '+sym.name)
        else assert(kind!==4 && a>=0x100000 && a<Math.max(j.image.memEnd,0x1f6d600))
        bindings.set(sym.name,'0x'+hex(a))
      }else assert(input.code.some(s=>s.n===sym.n)||ro.some(s=>sym.n===s.n)&&kind!==4)
      to.operands.set(off,kind===4?26:16)
      relocations++
    }
  }
  const layout=expected.map(p=>({addr:p.addr,size:p.ref.length,name:'.unit_'+p.id}))
  for(const s of ro)layout.push({addr:s.address,size:s.size,name:s.label})
  layout.sort((a,b)=>a.addr-b.addr)
  let prev=0
  for(const p of layout){
    assert(p.addr>=prev,'Overlapping section placement')
    prev=p.addr+p.size
  }
  const script='SECTIONS {\n'+layout.map(p=>'  '+p.name+' 0x'+hex(p.addr)+' : SUBALIGN(4) { *('+p.name+') }').join('\n')+'\n}\n'
  fs.writeFileSync(path.join(dir,'layout.ld'),script)
  fs.writeFileSync(path.join(dir,'labelled.o'),relabel(input,object))
  const exe=require('../paths.cjs').lld
  assert.equal(sha(fs.readFileSync(exe)),linkerSHA256)
  const result=spawnSync(exe,['-flavor','gnu','-m','elf32ltsmip','--build-id=none','-T','layout.ld',
    '-e','FUN_'+j.id,...[...bindings].map(([n,a])=>'--defsym='+n+'='+a),'-o','candidate.elf','labelled.o'],
    {cwd:dir,timeout:30000,windowsHide:true,encoding:'utf8'})
  if(result.error)throw result.error
  assert.equal(result.status,0,result.stdout+result.stderr)
  const output=elf(fs.readFileSync(path.join(dir,'candidate.elf')),2)
  assert.equal(output.entry,j.addr)
  assert.equal(output.code.length,expected.length)
  assert(!output.sections.some(s=>[4,9].includes(s.type)&&s.size))
  for(const [n,a] of bindings)assert(output.symbols.some(s=>s.name===n&&s.n===0xfff1&&s.addr===Number(a)))
  const parts=expected.map(p=>{
    const a=input.code.find(s=>s.id===p.id),b=output.code.find(s=>s.id===p.id)
    assert(b && b.addr===p.addr && a.size===b.size && b.name==='.unit_'+p.id)
    for(let off=0;off<a.size;off+=4){
      const shift=a.operands.get(off)||0
      assert.equal(a.data.readUInt32LE(off)>>>shift,b.data.readUInt32LE(off)>>>shift)
      const slot=imports.get(p.id+':'+off)
      if(slot!==undefined){
        const dest=(((b.addr+off+4)&0xf0000000)|((b.data.readUInt32LE(off)&0x03ffffff)<<2))>>>0
        assert.equal(dest,slot,'Linked call must address its registered stage entry')
      }
    }
    return {id:p.id,address:p.addr,bytes:b.size,sha256:sha(b.data),code:b.data}
  })
  const linkage={linker:linkerSHA256,bindings:Object.fromEntries(bindings),relocations,
    sections:parts.map(({code,...r})=>r)}
  assert.equal(output.ro.length,ro.length)
  const tables=ro.map(s=>{
    const t=output.ro.find(o=>o.name===s.label)
    assert(t&&t.addr===s.address&&t.size===s.size)
    for(let i=0;i<s.size;i++)if(!s.operands.has(i-(i%4)))assert.equal(t.data[i],s.data[i])
    return {address:s.address,bytes:s.size,sha256:sha(t.data),data:t.data}
  })
  if(tables.length===1)linkage.rodata={address:tables[0].address,bytes:tables[0].bytes,sha256:tables[0].sha256}
  if(tables.length>1)linkage.rodataSections=tables.map(({data,...r})=>r)
  return {linkage,parts,tables}
}
module.exports={linkUnit,readUnit:elf}

