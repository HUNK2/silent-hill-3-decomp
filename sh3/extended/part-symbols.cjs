// A call can enter a separately compiled function that Ghidra already
// assigned to a multipart body. Only publish a name after the owning unit
// passes its normal proof checks and an independent direct caller exists.
const fs=require('node:fs')
const path=require('node:path')
const assert=require('node:assert/strict')
const {hex,sha}=require('./inventory.cjs')
function references(main,all){
  const parts=new Map()
  for(const j of all.values())if(j.image===main)for(const p of j.sections){
    if(p.addr===j.addr||main.functions.has(p.id))continue
    // A GNU pair in one contiguous .text can have alignment words within
    // its second entry. Publication still requires proof of the full span.
    if(p.ref.length!==p.body&&(j.unitOnly||j.sections.length!==2||p!==j.sections[1]||j.addr!==j.lo))continue
    assert(!parts.has(p.id))
    parts.set(p.id,{j,p,callers:[]})
  }
  for(const caller of main.functions.values())for(const [a,b] of caller.spans){
    for(let pc=a;pc<b;pc+=4){
      const word=main.raw.readUInt32LE(pc-main.start+main.offset)
      if(word>>>26!==2&&word>>>26!==3)continue
      const item=parts.get(hex((word&0x03ffffff)*4))
      if(item&&item.j!==caller)item.callers.push({key:caller.key,pc:hex(pc)})
    }
  }
  return [...parts.values()].filter(q=>q.callers.length)
}
function resolve(main,all,folder,verify){
  const symbols=new Map()
  for(const {j,p,callers} of references(main,all)){
    const dir=folder(j),proof=path.join(dir,'match.json')
    if(!fs.existsSync(proof)||fs.existsSync(path.join(dir,'owner')))continue
    const r=JSON.parse(fs.readFileSync(proof,'utf8'))
    if(r.linked!=='unit')continue
    const source=fs.readFileSync(path.join(dir,'candidate.c'))
    const gnu=require('./ee-gcc.cjs')
    if(r.options?.some(gnu.isGcc))gnu.verify(j,r,source)
    else verify(j,r,source)
    const adjacent=r.linkage.adjacent
    if(adjacent){
      assert(r.options.some(gnu.isGcc))
      assert.deepEqual(adjacent,require('./ee-adjacent.cjs').expected(j))
    }else if(p.ref.length!==p.body)continue
    const section=(adjacent||r.linkage.sections).find(s=>s.id===p.id)
    assert(section&&section.address===p.addr&&section.bytes===p.ref.length&&section.sha256===sha(p.ref))
    symbols.set(p.id,{owner:j.key,callers,bytes:p.body,sha256:section.sha256})
  }
  return symbols
}
module.exports={references,resolve}

