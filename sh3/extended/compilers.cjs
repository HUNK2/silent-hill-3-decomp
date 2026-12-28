// Explicit compiler selection for the secondary queue. Preserve the
// original Metrowerks path for every existing candidate and receipt.
const mw=require('./build.cjs')
const gcc=require('./ee-gcc.cjs')
const select=options=>options?.some(gcc.isGcc)?gcc:mw
function flagsFor(j,options,linked,source){
  const flags=select(options).flagsFor(j,options,linked,source)
  if(source&&select(options)===gcc&&options?.some(s=>s.startsWith('--ps2-')))
    require('./hardware.cjs').prepare(j,options,options.includes('--ee-296')?'ee-296':'ee-gcc',linked,source)
  return flags
}
function build(j,owner,src,linked,options=[],diff){
  return select(options).build(j,owner,src,linked,options,diff)
}
function verify(j,receipt,src){
  select(receipt.options).verify(j,receipt,src)
  require('./vu-symbols.cjs').verify(j.image,receipt)
}
module.exports={...mw,flagsFor,build,verify}
