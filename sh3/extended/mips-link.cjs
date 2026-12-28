// Resolve declared external PS2 symbols with LLD. Never read the expected code here.
const fs = require('node:fs')
const path = require('node:path')
const {spawnSync} = require('node:child_process')
const assert = require('node:assert/strict')
const sha = b => require('node:crypto').createHash('sha256').update(b).digest('hex')
const linkerSHA256 = '8df92c6060a3b001e57b63980b2a51c16f8e7113920af17df4a0053ce75a1cfd'

function parse(b, type, adjacentIds) {
  const u=i=>b.readUInt32LE(i), h=i=>b.readUInt16LE(i)
  assert.equal(b.subarray(0,6).toString('hex'),'7f454c460101')
  assert(h(16)===type && h(18)===8 && h(46)===40, 'Invalid MIPS ELF')
  const sections=Array.from({length:h(48)},(_,n)=>{
    const i=u(32)+40*n
    return {n,nameOffset:u(i),type:u(i+4),addr:u(i+12),offset:u(i+16),size:u(i+20),
      link:u(i+24),info:u(i+28),stride:u(i+36)}
  })
  function str(section,offset) {
    const start=section.offset+offset, end=b.indexOf(0,start)
    assert(section.type===3 && end>=start && end<section.offset+section.size)
    return b.toString('ascii',start,end)
  }
  for (const s of sections) s.name=str(sections[h(50)],s.nameOffset)
  const syms=sections.filter(s=>s.type===2)
  assert(syms.length===1 && syms[0].stride===16 && syms[0].size%16===0)
  const table=syms[0]
  const symbols=Array.from({length:table.size/16},(_,k)=>{
    const i=table.offset+k*16
    return {name:str(sections[table.link],u(i)),value:u(i+4),size:u(i+8),kind:b[i+12]&15,local:b[i+12]<16,section:h(i+14)}
  })
  const text=sections.filter(s=>s.name==='.text')
  let helper
  if(!adjacentIds&&type===1&&text.length===2){
    const locals=symbols.filter(s=>s.kind===2 && s.local && text.some(t=>t.n===s.section))
    assert(locals.length===1 && /^FUN_[\da-fA-F]{8}$/.test(locals[0].name),'Need one named static helper')
    const sym=locals[0],section=sections[sym.section]
    assert(sym.value===0&&sym.size===section.size&&section.size>0&&section.type===1)
    assert(!sections.some(s=>s.info===section.n&&[4,9].includes(s.type)&&s.size),'Helper needs its own relocations')
    helper={id:sym.name.slice(4).toLowerCase(),section,bytes:b.subarray(section.offset,section.offset+section.size)}
    text.splice(text.indexOf(section),1)
  }
  assert(text.length===1 && text[0].type===1 && text[0].size>0 && text[0].size%4===0)
  const t=text[0], bytes=b.subarray(t.offset,t.offset+t.size)
  assert.equal(bytes.length,t.size)
  const rel=sections.filter(s=>s.info===t.n && [4,9].includes(s.type) && s.size)
  const funcs=symbols.filter(s=>s.section===t.n && s.kind===2)
  let adjacent
  if(adjacentIds){
    adjacent=require('./ee-adjacent.cjs').layout(b,sections,symbols,t,bytes,adjacentIds)
    funcs.sort((a,b)=>a.value-b.value)
  }else assert(funcs.length===1 && funcs[0].value===t.addr && funcs[0].size===t.size,'Need one whole C function')
  const ro=sections.filter(s=>s.name==='.rodata' && s.size)
  assert(ro.length<=1,'Expected at most one .rodata section')
  return {bytes,rel,table,symbols,name:funcs[0].name,address:t.addr,entry:u(24),ro:ro[0],sections,text:t,helper,
    ...(adjacent?{adjacent}:{})}
}

// MWCC emits a separate section named .text for every function. Give the
// static helper a distinct section name so LLD can locate both VMAs. Only
// ELF name metadata changes in this temporary input, never instruction data.
function labelHelper(object,input){
  const base=object.readUInt32LE(32),strings=base+40*object.readUInt16LE(50)
  const pos=object.readUInt32LE(strings+16),size=object.readUInt32LE(strings+20)
  const names=Buffer.concat([object.subarray(pos,pos+size),Buffer.from('.helper\0')])
  const copy=Buffer.concat([object,names])
  copy.writeUInt32LE(object.length,strings+16)
  copy.writeUInt32LE(names.length,strings+20)
  copy.writeUInt32LE(size,base+40*input.helper.section.n)
  for(const s of input.sections) if(s.type!==8 && s.size){
    assert(copy.subarray(s.offset,s.offset+s.size).equals(object.subarray(s.offset,s.offset+s.size)))
  }
  return copy
}

function link(dir, object, id, image, profile, adjacentIds, candidateSource) {
  const knownFunctions=image.known
  if(adjacentIds)assert(profile==='libgcc'&&adjacentIds[0]===id)
  const compiledSource=fs.readFileSync(path.join(dir,'candidate.c'))
  if(candidateSource!==undefined)assert(Buffer.isBuffer(candidateSource)&&candidateSource.length>0&&
    compiledSource.subarray(-candidateSource.length).equals(candidateSource),'Mismatched candidate metadata')
  if(!profile&&!adjacentIds&&(candidateSource??compiledSource).includes('SH3_TAIL_ENTRY'))
    return require('./tail-entries.cjs').linkTail(dir,object,image,id,candidateSource??compiledSource)
  const input=parse(object,1,adjacentIds)
  assert(/^[a-f0-9]{8}$/.test(id) && input.address===0)
  assert(input.rel.length===1,'Expected one relocation section for .text')
  const r=input.rel[0]
  assert(r.type===9 && r.link===input.table.n && r.stride===8 && r.size%8===0,'Expected MIPS REL records')
  // A hardware unit starts with pinned helper definitions. Only the unchanged
  // candidate suffix may supply a read-only table address to the linker.
  const annotation=(candidateSource??compiledSource).toString('utf8')
    .match(/^\s*\/\*\s*SH3_RODATA\s+(0x[\da-fA-F]{8})\s*\*\//)
  const roAddress=annotation && Number(annotation[1])
  if(input.ro){
    assert(roAddress && roAddress%4===0 && roAddress>=image.start && roAddress+input.ro.size<=image.dataEnd,
      'Place /* SH3_RODATA 0xXXXXXXXX */ at the top of the source with the original .rodata address')
    const rr=input.sections.filter(s=>s.info===input.ro.n && [4,9].includes(s.type) && s.size)
    for(const segment of rr){
      assert(segment.type===9 && segment.link===input.table.n && segment.stride===8 && segment.size%8===0)
      for(let i=segment.offset;i<segment.offset+segment.size;i+=8){
        const off=object.readUInt32LE(i), info=object.readUInt32LE(i+4)
        assert(off%4===0 && off+4<=input.ro.size && (info&255)===2 &&
          input.symbols[info>>>8]?.section===input.text.n,'Only local R_MIPS_32 jump table entries are supported')
      }
    }
  }else assert(!annotation,'No .rodata in this object')
  const bindings=new Map(), changes=new Map()
  const vuSymbols=new Map()
  const helper=input.helper
  let helperCalls=0
  const adjacentCalls=[]
  const kernelCalls=[]
  for(let i=r.offset;i<r.offset+r.size;i+=8) {
    const off=object.readUInt32LE(i), info=object.readUInt32LE(i+4), kind=info&255
    const symbol=input.symbols[info>>>8]
    assert(off%4===0 && off<input.bytes.length && !changes.has(off),'Invalid relocation position')
    assert(symbol,'Unknown relocation symbol')
    let m=/^(FUN|D)_([0-9a-fA-F]{8})$/.exec(symbol.name)
    if(!m&&profile==='libgcc'){
      const {helpers}=require('./libgcc.cjs')
      if(Object.hasOwn(helpers,symbol.name)){
        // Direct, unoffset J or JAL to a fixed, inventoried external routine.
        // Preserve the actual symbol name in the linker command and receipt.
        assert(symbol.section===0&&!symbol.local&&!symbol.value&&!symbol.size)
        assert(kind===4 && !(input.bytes.readUInt32LE(off)&0x3ffffff))
        m=[symbol.name,'FUN',helpers[symbol.name]]
      }
    }
    if(symbol.name.startsWith('KERNEL_')){
      assert(profile==='libgcc'&&!adjacentIds&&!helper&&!symbol.local&&symbol.section===0&&!symbol.value&&!symbol.size)
      const dest=require('./kernel-link.cjs').resolve(image,id,symbol.name,kind,input.bytes.readUInt32LE(off),input.bytes.length)
      bindings.set(symbol.name,dest.alias)
      kernelCalls.push({name:symbol.name,off,...dest})
      m=[symbol.name,'FUN',dest.stored]
    }else if(symbol.name.startsWith('EE_')){
      assert(!profile&&!symbol.local&&symbol.section===0&&!symbol.value&&!symbol.size)
      const addr=require('./ee-layout.cjs').resolve(image,id,symbol.name,kind,input.bytes.readUInt32LE(off))
      bindings.set(symbol.name,addr)
    }else if(symbol.name.startsWith('OVL_')){
      assert(!profile&&!symbol.local&&symbol.section===0&&!symbol.value&&!symbol.size)
      const addr=require('./stage-imports.cjs').resolve(image,symbol.name,kind,input.bytes.readUInt32LE(off))
      bindings.set(symbol.name,addr)
    }else if(symbol.name.startsWith('VU_')){
      assert(!profile&&!symbol.local&&symbol.section===0&&!symbol.value&&!symbol.size)
      const word=input.bytes.readUInt32LE(off)
      assert((kind===5&&word>>>26===15)||(kind===6&&word>>>26===9),'Use a VU offset as an address constant only')
      assert.equal(word&65535,0,'VU offsets must bind without an addend')
      const vu=require('./vu-symbols.cjs').resolve(image,symbol.name)
      vuSymbols.set(symbol.name,vu)
      bindings.set(symbol.name,'0x'+vu.offset.toString(16).padStart(8,'0'))
    }else if(input.ro && symbol.section===input.ro.n){
      assert(kind===5 || kind===6,'Unsupported local data reference')
    }else if(adjacentIds&&symbol.section===input.text.n){
      const part=require('./ee-adjacent.cjs').localJump(input,symbol,kind,off)
      adjacentCalls.push({off,dest:parseInt(id,16)+part.offset})
      m=['FUN_'+part.id,'FUN',part.id]
    }else if(helper && symbol.section===helper.section.n){
      assert(kind===4 && m && m[2].toLowerCase()===helper.id && knownFunctions.has(helper.id) && helper.id!==id)
      helperCalls++
    }else{
      assert(symbol.section===0,'Only external and .rodata references are supported')
      assert(m,'Use an extern named FUN_XXXXXXXX or D_XXXXXXXX for '+symbol.name)
      const addr=parseInt(m[2],16)
      if(m[1]==='FUN') assert(knownFunctions.has(m[2].toLowerCase()),'Unknown function '+symbol.name)
      else {
        const ram=addr>=0x100000 && addr<0x1f6d600
        const overlay=image.space!=='main' && addr>=image.start && addr<image.memEnd
        const hw=(addr>=0x10000000&&addr<0x10010000)||(addr>=0x12000000&&addr<0x12002000)
        assert(ram || overlay || hw,'Symbol lies outside the loaded image and supported EE hardware registers')
      }
      bindings.set(symbol.name,'0x'+m[2].toLowerCase())
    }
    const op=input.bytes.readUInt32LE(off)>>>26
    if(kind===4) assert((m?.[1]==='FUN'||symbol.name.startsWith('OVL_')) && (op===2||op===3),'Expected J or JAL')
    else if(kind===5) assert(op===15,'Expected LUI for R_MIPS_HI16')
    else assert(kind===6,'Unsupported relocation '+kind)
    changes.set(off,kind===4?26:16)
  }
  const exe=require('../paths.cjs').lld
  assert.equal(sha(fs.readFileSync(exe)),linkerSHA256,'Unexpected LLD build')
  // Some original entry points have 8-byte alignment. Keep the exact target VMA.
  const roLayout=input.ro?' .rodata '+annotation[1]+' : SUBALIGN(4) { *(.rodata) }':''
  const codeSections=['.text 0x'+id+' : SUBALIGN(4) { *(.text) }']
  if(helper){
    assert(helperCalls>0,'Unused static helper')
    const layout='.helper 0x'+helper.id+' : SUBALIGN(4) { *(.helper) }'
    if(helper.id<id)codeSections.unshift(layout)
    else codeSections.push(layout)
    fs.writeFileSync(path.join(dir,'labelled.o'),labelHelper(object,input))
  }
  fs.writeFileSync(path.join(dir,'layout.ld'),'SECTIONS { '+codeSections.join(' ')+roLayout+' }\n')
  const args=['-flavor','gnu','-m','elf32ltsmip','--build-id=none','-T','layout.ld','-e',input.name,
    ...Array.from(bindings,([n,a])=>'--defsym='+n+'='+a),'-o','candidate.elf',helper?'labelled.o':'candidate.o']
  const p=spawnSync(exe,args,{cwd:dir,encoding:'utf8',timeout:30000,windowsHide:true})
  if(p.error) throw p.error
  assert(p.status===0,p.stdout+p.stderr)
  const linked=fs.readFileSync(path.join(dir,'candidate.elf'))
  const output=parse(linked,2,adjacentIds)
  assert(output.entry===parseInt(id,16) && output.address===output.entry && output.name===input.name)
  assert(output.bytes.length===input.bytes.length && !output.rel.length,'Unexpected output size or unresolved references')
  for(const [name,addr] of bindings) {
    assert(output.symbols.some(s=>s.name===name && s.value===Number(addr) && s.section===0xfff1),'Incorrect binding '+name)
  }
  // Independently reject changes outside the relocated operands. The workflow
  // then compares the *entire* output to the disc, including every operand.
  for(let i=0;i<input.bytes.length;i+=4) {
    const shift=changes.get(i)||0
    assert.equal(output.bytes.readUInt32LE(i)>>>shift,input.bytes.readUInt32LE(i)>>>shift)
  }
  const linkage={linker:linkerSHA256,bindings:Object.fromEntries(bindings),relocations:changes.size}
  if(kernelCalls.length){
    for(const {off,alias} of kernelCalls)
      assert.equal((output.bytes.readUInt32LE(off)&0x03ffffff)*4,Number(alias),'Incorrect kernel jump')
    linkage.kernelCalls=kernelCalls
  }
  if(adjacentIds){
    assert(adjacentCalls.length>0,'Missing direct relocation to the second routine')
    assert.deepEqual(output.adjacent,input.adjacent,'Linker changed function boundaries')
    for(const {off,dest} of adjacentCalls){
      assert.equal((output.bytes.readUInt32LE(off)&0x03ffffff)*4,dest,'Incorrect adjacent target')
    }
    linkage.adjacent=require('./ee-adjacent.cjs').evidence(output.adjacent,output.address,output.bytes)
  }
  if(vuSymbols.size)linkage.vuSymbols=Object.fromEntries(vuSymbols)
  if(helper){
    const part=output.sections.find(s=>s.name==='.helper')
    assert(part && part.addr===parseInt(helper.id,16) && part.size===helper.bytes.length)
    assert(linked.subarray(part.offset,part.offset+part.size).equals(helper.bytes),'Helper bytes changed')
    linkage.helper={id:helper.id,bytes:part.size,sha256:sha(helper.bytes)}
  }
  let rodata
  if(input.ro){
    assert(output.ro && output.ro.addr===roAddress && output.ro.size===input.ro.size,'Incorrect .rodata layout')
    rodata=linked.subarray(output.ro.offset,output.ro.offset+output.ro.size)
    linkage.rodata={address:roAddress,bytes:rodata.length,sha256:sha(rodata)}
  }
  return {code:output.bytes,linkage,rodata}
}
module.exports={link,linkerSHA256,parse}
