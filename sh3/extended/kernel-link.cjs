// Three small runtime libraries are stored inside the main executable and
// copied into KSEG0. Derive their addresses from the *loader* routines.
// The caller being built is never a source for its own symbol bindings.
const assert=require('node:assert/strict')
const {fromImage,sha,hex}=require('./inventory.cjs')

// Main loader, byte length, start of the six instructions preparing the
// copy, helper address, and digest from the independently rebuilt loader.
const loaders=[
  ['00108f78',196,48,0x00108f10,'4edb466e509932616bbb83dce7fabe55ac7f06bd26749a8ca34c9b8e7145d53a'],
  ['00109a38',172,56,0x00109978,'985da8892f1306db3c66eec3eb7f2b232d1d62b3738b821c183eb8e06f3d4ce9'],
  ['00109df0',212,72,0x00109d98,'589afaa26dc627520cecff69bb4d55771555a44f42844a5a170df46be98c39da']
]

function copies(image){
  assert.equal(image.space,'main','Kernel copies belong to the main image')
  return loaders.map(([loader,length,offset,helper,digest])=>{
    const code=fromImage(image,parseInt(loader,16),length)
    assert.equal(sha(code),digest,'Unexpected kernel loader '+loader)
    const words=Array.from({length:6},(_,i)=>code.readUInt32LE(offset+4*i))
    assert.equal(words[4],0x0c000000+helper/4)
    const immediate=op=>{
      const matches=words.filter(w=>w>>>16===op)
      assert.equal(matches.length,1,'Unexpected kernel copy operands')
      return matches[0]&65535
    }
    // lui a1 / addiu a1, lui a0 / ori a0, and li a2. The delay slot
    // supplies either the low destination half or the copy length.
    const source=immediate(0x3c05)*65536+(immediate(0x24a5)<<16>>16)
    const runtime=immediate(0x3c04)*65536+immediate(0x3484)
    const bytes=immediate(0x2406)
    assert(bytes>0&&bytes<32768&&source>=image.start&&source+bytes<=image.dataEnd)
    assert(runtime>=0x80000000&&runtime+bytes<=0x90000000)
    return {loader,source,runtime,bytes}
  })
}

function resolve(image,id,name,kind,word,span){
  const m=/^KERNEL_([0-9a-f]{8})$/.exec(name)
  assert(m&&image.known.has(m[1])&&image.functions.has(id),'Use an inventoried kernel routine')
  assert(kind===4&&(word===0x08000000||word===0x0c000000),'Kernel calls require a direct J or JAL without an addend')
  const caller=parseInt(id,16),callee=parseInt(m[1],16)
  assert(Number.isSafeInteger(span)&&span>0&&!(span%4)&&!(caller%4)&&!(callee%4))
  const blocks=copies(image).filter(b=>caller>=b.source&&caller+span<=b.source+b.bytes&&
    callee>=b.source&&callee<b.source+b.bytes)
  assert.equal(blocks.length,1,'Caller and callee must share one kernel copy')
  const b=blocks[0],runtime=b.runtime+(callee-b.source)
  // LLD links the stored image. A MIPS J/JAL takes its top four address
  // bits from the runtime PC, so the low 28 bits are the link-time alias.
  return {loader:b.loader,stored:m[1],runtime:'0x'+hex(runtime),alias:'0x'+hex(runtime&0x0fffffff)}
}

function verify(j,linkage){
  const names=Object.keys(linkage.bindings).filter(k=>k.startsWith('KERNEL_'))
  if(!names.length){
    assert(!linkage.kernelCalls,'Unexpected kernel relocation evidence')
    return
  }
  const seen=new Set(),offsets=new Set()
  assert(Array.isArray(linkage.kernelCalls)&&linkage.kernelCalls.length<=linkage.relocations)
  for(const entry of linkage.kernelCalls){
    const {name,off}=entry
    assert(names.includes(name)&&Number.isSafeInteger(off)&&off>=0&&off%4===0&&off+4<=j.span&&!offsets.has(off))
    const instruction=fromImage(j.image,j.lo+off,4).readUInt32LE(0)
    const dest=resolve(j.image,j.id,name,4,(instruction>>>26)*0x4000000,j.span)
    assert.deepEqual(entry,{name,off,...dest})
    assert.equal(linkage.bindings[name],dest.alias)
    assert.equal((instruction&0x03ffffff)*4,Number(dest.alias),'Original jump is to another kernel routine')
    seen.add(name)
    offsets.add(off)
  }
  assert.equal(seen.size,names.length)
}
module.exports={copies,resolve,verify}
