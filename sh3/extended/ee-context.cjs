// EE GCC 2.96 compiles a whole file at once, and a function defined earlier in
// the file can change the code of a later one that calls it. As in the MWCC
// queue, a source may define such earlier functions under SH3_CONTEXT tags.
// Every one must already be matched with this same compiler profile. It is
// compiled again, compared in full, and never credited twice.
'use strict'
const assert=require('node:assert/strict')
const fs=require('node:fs'),path=require('node:path')
const {fromImage,sha,hex}=require('./inventory.cjs')
const TAG=/\/\*\s*SH3_CONTEXT\s+0x([\da-fA-F]{8})\s*\*\//g
const tags=source=>[...source.toString().matchAll(TAG)].map(m=>m[1].toLowerCase())
const uses=(linked,source)=>linked==='unit'&&!!source&&source.includes('SH3_CONTEXT')
function expected(j,source,options){
  assert(options.includes('--ee-296'),'Context functions require EE 2.96')
  assert(!options.some(x=>x.startsWith('--ps2-')),'Hardware helpers are not supported with GNU context')
  assert(!/SH3_RODATA/.test(source.toString()),'Read-only tables are not supported with GNU context')
  assert(!j.unitOnly&&j.lo===j.addr&&j.ref.length===j.span,'Context needs a contiguous target')
  assert.deepEqual(j.ref,fromImage(j.image,j.lo,j.span))
  const ids=tags(source),list=[];let prior=0
  assert(ids.length&&ids.length===source.toString().split('SH3_CONTEXT').length-1,'Malformed context tag')
  for(const id of ids){
    // Later entry points have their own list, but share the main executable.
    const {main}=require('./build.cjs')
    const p=j.image.functions.get(id)||(j.image.raw===main.raw?main.functions.get(id):undefined)
    assert(p&&!p.unitOnly&&p.lo===p.addr&&p.lo+p.span<=j.lo&&p.addr>=prior,
      'Context must be a complete earlier function in address order in this image')
    // Required here because compilers.cjs loads this module.
    const dir=require('./build.cjs').folder(p),file=path.join(dir,'match.json')
    assert(fs.existsSync(file),'Unverified context '+id)
    const r=JSON.parse(fs.readFileSync(file)),ref=fromImage(p.image,p.lo,p.span)
    assert(r.exact===true&&r.differences===0&&r.key===p.key&&r.spanBytes===p.span&&r.text===sha(ref)&&
      r.source===sha(fs.readFileSync(path.join(dir,'candidate.c'))),'Invalid context receipt '+id)
    assert.deepEqual([...r.options].sort(),[...options].sort(),'Context was matched with other compiler options: '+id)
    assert.equal(r.compiler,require('./ee-linux.cjs').compiler)
    list.push({id,addr:p.addr,ref,context:true});prior=p.lo+p.span
  }
  list.push({id:hex(j.addr),addr:j.addr,ref:j.ref})
  assert.equal(new Set(list.map(p=>p.id)).size,list.length)
  return list
}
module.exports={expected,uses,tags}
