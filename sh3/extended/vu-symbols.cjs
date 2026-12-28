// A VU microinstruction label is an absolute byte offset in local program
// memory. Never treat that offset as an EE pointer or a callable EE symbol.
// Two packet accessors are independently compiled at 001b3000 and 001b31d0.
const assert=require('node:assert/strict')
const {fromImage,hex,sha}=require('./inventory.cjs')
const programs=Object.freeze({
  '00342e80':'e226802fea6b7b508674668ced243dfbc80e63b00c3552b9a03b5f00c9c9302b',
  '00345560':'ccbb11ab9d7054f473f5cbc827619ff8d13cb4f0598be8aa5180bf1f8f6fab53'
})
function inspect(image,id){
  assert(image.space==='main'||image.space==='found','Microprogram bindings require the main executable')
  if(image.space==='found'){
    // Recovered entry points have a separate function map but use SLUS_206.22.
    assert.equal(image.start,0x100000)
    assert.equal(image.offset,1408)
    assert.equal(sha(image.raw),'49b29e7a74522cc86e9ec442416e438ec013533472245fec3b01fbe622497809')
  }
  assert(Object.hasOwn(programs,id),'Unverified microprogram packet')
  const start=parseInt(id,16)
  const tag=fromImage(image,start,16)
  assert.equal(tag.readUInt32LE(0)>>>16,0x6000,'Expected DMA return tag')
  const size=(tag.readUInt16LE(0)+1)*16
  const data=fromImage(image,start,size)
  assert.equal(sha(data),programs[id],'Unexpected microprogram data')
  const chunks=[]
  let pc=0
  for(let pos=8;pos<size;){
    assert.equal(data.readUInt32LE(pos),0,'Expected a VIF NOP')
    const mpg=data.readUInt32LE(pos+4)
    assert.equal(mpg>>>24,0x4a,'Expected an MPG upload')
    assert.equal(mpg&65535,pc,'Discontinuous microprogram upload')
    const count=(mpg>>>16&255)||256
    chunks.push({address:start+pos+8,first:pc,count})
    pc+=count
    pos+=8+8*count
    assert(pos<=size&&pc<=2048,'Outside microprogram memory')
  }
  return {address:start,bytes:size,sha256:programs[id],instructions:pc,chunks}
}
function resolve(image,name){
  const match=/^VU_([\da-f]{8})_([\da-f]{8})$/.exec(name)
  assert(match,'Use VU_PACKET_OFFSET with eight hex digits per field')
  const program=inspect(image,match[1])
  const offset=parseInt(match[2],16)
  assert.equal(offset%8,0,'Unaligned microinstruction')
  const pc=offset/8
  const part=program.chunks.find(x=>x.first<=pc&&pc<x.first+x.count)
  assert(part,'Offset outside uploaded VU code')
  return {packet:program.address,sha256:program.sha256,offset,pc,
    address:part.address+(pc-part.first)*8}
}
function verify(image,receipt){
  const bindings=receipt.linkage?.bindings||{}
  const actual=receipt.linkage?.vuSymbols
  const expected={}
  for(const [name,addr] of Object.entries(bindings))if(name.startsWith('VU_')){
    expected[name]=resolve(image,name)
    assert.equal(addr,'0x'+hex(expected[name].offset))
  }
  if(Object.keys(expected).length)assert.deepEqual(actual,expected)
  else assert.equal(actual,undefined)
}
module.exports={inspect,resolve,verify}
