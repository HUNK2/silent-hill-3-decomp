// A main inventory row can contain a wrapper that tail-calls the next
// routine. Keep it as one scoring target. Each source function must occupy
// its own complete compiler section, with no inserted alignment or gaps.
'use strict'
const assert=require('node:assert/strict')
const {hex,fromImage}=require('./inventory.cjs')

function boundaries(image,id,source){
  const tags=[...source.toString('utf8').matchAll(/\/\*\s*SH3_TAIL_ENTRY\s+(0x[\da-f]{8})\s*\*\//g)]
  assert.equal(tags.length,1,'Declare exactly one tail entry')
  const j=image.functions.get(id)
  assert(image.space==='main'&&j?.image===image&&j.key==='main-'+id&&j.id===id&&
    j.lo===j.addr&&j.span===j.bytes&&j.end===j.addr+j.span&&id===hex(j.addr),
    'Tail entries require one full main function')
  assert.deepEqual(j.spans,[[j.addr,j.end]],'Expected one uninterrupted inventory range')
  const next=Number(tags[0][1]),other=hex(next)
  assert(next%4===0&&next>=j.addr+8&&next+8<=j.end,'Tail entry outside the function')
  assert(!image.functions.has(other)&&!image.known.has(other),'Entry is already separately catalogued')
  const ref=fromImage(image,j.addr,j.bytes)
  const split=next-j.addr
  assert.equal(ref.readUInt32LE(split-8),0x08000000|(next>>>2),'Expected a direct J over its delay slot')
  // Do not split a label inside a larger branch graph. The final J must
  // be the sole direct transfer between the two bodies in this range.
  for(let pos=0;pos<ref.length;pos+=4){
    if(pos===split-8)continue
    const word=ref.readUInt32LE(pos),op=word>>>26,pc=j.addr+pos
    let dst
    if(op===2||op===3)dst=(((pc+4)&0xf0000000)|((word&0x3ffffff)<<2))>>>0
    else if((op===1&&[0,1,2,3,16,17,18,19].includes((word>>>16)&31))||
      (op>=4&&op<=7)||(op>=20&&op<=23)||(op>=16&&op<=18&&((word>>>21)&31)===8))
      dst=pc+4+((word<<16)>>14)
    if(dst>=j.addr&&dst<j.end)assert((pc<next)===(dst<next),'Branch crosses the tail entry')
  }
  return [{id,addr:j.addr,ref:ref.subarray(0,split)},{id:other,addr:next,ref:ref.subarray(split)}]
}

function linkTail(dir,object,image,id,source){
  const {linkUnit,readUnit}=require('./unit-link.cjs')
  const parts=boundaries(image,id,source)
  const [first,second]=parts
  const input=readUnit(object,1)
  assert.deepEqual(input.code.map(s=>s.id),[first.id,second.id],'Define both functions in address order')
  const [wrapper,tail]=input.code
  assert.equal(wrapper.size,first.ref.length,'Wrapper size must reach the adjacent entry exactly')
  assert.equal(wrapper.data.readUInt32LE(wrapper.size-8),0x08000000,'Expected an unoffset direct tail jump')
  assert(input.ro.length<=1,'Only one optional table is supported in a tail pair')
  const fns=input.symbols.filter(s=>s.type===2)
  assert(fns.every(s=>s.binding===1),'Both tail functions must be global')
  let edges=0
  for(const r of input.sections.filter(s=>s.info===wrapper.n&&s.type===9)){
    for(let i=0;i<r.size;i+=8){
      const off=r.data.readUInt32LE(i),info=r.data.readUInt32LE(i+4),sym=input.symbols[info>>>8]
      if(sym?.n!==tail.n)continue
      assert(off===wrapper.size-8&&(info&255)===4&&sym.name===tail.fn&&sym.addr===0,
        'Expected a single direct R_MIPS_26 relocation to the next function')
      edges++
    }
  }
  assert.equal(edges,1,'Tail jump must relocate to the second definition')
  const result=linkUnit(dir,object,{id,addr:first.addr,image},parts,source)
  const [a,b]=result.parts
  assert(a.address+a.bytes===b.address&&b.address===second.addr,'Nonadjacent linked sections')
  assert.equal(a.code.readUInt32LE(a.bytes-8),0x08000000|(b.address>>>2),'Wrong linked tail jump')
  // Only the compiler output goes to the existing whole-span comparison.
  return {code:Buffer.concat([a.code,b.code]),linkage:result.linkage,rodata:result.tables[0]?.data}
}
module.exports={linkTail,boundaries}
