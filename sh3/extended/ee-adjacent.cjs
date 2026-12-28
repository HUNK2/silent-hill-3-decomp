// GNU can place two separately callable routines in one contiguous .text.
// The inventory, compiler and linker must independently agree on both entries.
// There is no section placement or byte insertion between these routines.
'use strict'
const assert=require('node:assert/strict')
const {fromImage,hex,sha}=require('./inventory.cjs')

function expected(j){
  assert(j.space==='main'&&j.key==='split-'+j.id&&!j.unitOnly&&j.sections?.length===2,
    'Adjacent GNU units require two inventoried entries in a contiguous main span')
  assert(j.image.functions.get(j.id)===j&&j.addr===j.lo&&j.id===hex(j.addr))
  assert.deepEqual(j.ref,fromImage(j.image,j.lo,j.span))
  const [a,b]=j.sections
  assert(a.addr===j.lo&&b.end===j.lo+j.span&&a.end<=b.addr)
  assert(b.addr%8===0&&b.addr-a.end<8,'Expected neighboring GNU entries')
  assert(j.ref.subarray(a.end-j.lo,b.addr-j.lo).every(byte=>byte===0),'Nonzero inter-function gap')
  assert(j.spans.some(([start])=>start===b.addr),'Missing second entry in the original ranges')
  let callsSecond=false
  for(const [start,end] of j.spans){
    assert(start<end&&j.sections.some(p=>start>=p.addr&&end<=p.end))
    if(start>=b.addr)continue
    for(let pc=start;pc<end;pc+=4){
      const word=j.ref.readUInt32LE(pc-j.lo)
      if([2,3].includes(word>>>26)&&(word&0x03ffffff)*4===b.addr)callsSecond=true
    }
  }
  assert(callsSecond,'The first routine must directly call or jump to the second')
  assert.equal(a.body+b.body,j.bytes)
  return j.sections.map(p=>{
    assert(p.id===hex(p.addr)&&p.addr<p.end&&p.ref.length===p.end-p.addr)
    assert.equal(p.body,j.spans.filter(([s])=>s>=p.addr&&s<p.end).reduce((n,[s,e])=>n+e-s,0))
    assert.deepEqual(p.ref,fromImage(j.image,p.addr,p.ref.length))
    return {id:p.id,address:p.addr,bytes:p.ref.length,sha256:sha(p.ref)}
  })
}

// Only the approved names reach the linker. Offsets and sizes come from ELF.
function layout(elf,sections,symbols,text,bytes,ids){
  assert.equal(ids.length,2)
  const executable=sections.filter(s=>s.size&&(elf.readUInt32LE(elf.readUInt32LE(32)+40*s.n+8)&4))
  assert(executable.length===1&&executable[0]===text,'Expected exactly one executable section')
  const functions=symbols.filter(s=>s.kind===2&&s.section!==0).sort((a,b)=>a.value-b.value)
  assert.equal(functions.length,2,'Define exactly two GNU functions')
  let end=0
  const parts=functions.map((fn,i)=>{
    const offset=fn.value-text.addr
    assert(fn.section===text.n&&!fn.local&&fn.size>0&&fn.size%4===0,'Both entries must be global .text functions')
    assert.equal(fn.name,'FUN_'+ids[i],'Define both functions in original address order')
    assert(i===0?offset===0:offset%8===0&&offset>=end&&offset-end<8,'Invalid compiler function alignment')
    assert(bytes.subarray(end,offset).every(v=>v===0),'Unexpected instructions between functions')
    end=offset+fn.size
    return {id:ids[i],offset,bytes:fn.size}
  })
  assert.equal(end,bytes.length,'Unaccounted bytes at the end of .text')
  return parts
}

function localJump(input,symbol,kind,site){
  const [first,second]=input.adjacent
  const word=input.bytes.readUInt32LE(site)
  assert(kind===4&&[2,3].includes(word>>>26),'Only direct adjacent calls are supported')
  assert(symbol.section===input.text.n&&((symbol.kind===3&&symbol.local&&!symbol.value)||
    (symbol.kind===2&&!symbol.local&&symbol.name==='FUN_'+second.id&&symbol.value===second.offset)))
  assert(site<first.bytes&&symbol.value+(word&0x03ffffff)*4===second.offset,
    'Adjacent call must target the exact second function entry')
  return second
}

function evidence(parts,base,code){
  return parts.map(p=>({id:p.id,address:base+p.offset,bytes:p.bytes,
    sha256:sha(code.subarray(p.offset,p.offset+p.bytes))}))
}
module.exports={expected,layout,localJump,evidence}
