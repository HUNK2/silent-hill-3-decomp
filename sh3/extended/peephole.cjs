// Evidence for MWCC code whose peephole pass was off. Each test looks for an
// instruction that the pass removes or folds within straight-line code.
const ends=/^(?:b|j|syscall|sync)/
// A constant that is replaced before anything reads it.
function deadConstant(ops){
  return ops.some((s,i)=>{
    const r=/^li (\w+),/.exec(s)?.[1]
    if(!r)return false
    for(const op of ops.slice(i+1)){
      if(ends.test(op))return false
      const [first,...rest]=op.slice(op.indexOf(' ')+1).split(/[,()]/)
      if(rest.includes(r)||(first===r&&/^(?:s[bhwdq]|swc1|mult|div|mt|c\.|dmt|ctc|qmt)/.test(op)))return false
      if(first===r)return true
    }
    return false
  })
}
// A 16-bit mask directly before a halfword store of the same register.
function redundantMask(ops){
  return ops.some((s,i)=>{
    const r=/^andi (\w+),\w+,0xffff$/.exec(s)?.[1]
    return r&&(ops[i+1]||'').startsWith('sh '+r+',')
  })
}
// A store through base plus constant that was not folded into its offset.
// Stack addresses do not count, because helpers take them as arguments.
function unfoldedAddress(ops){
  return ops.some((s,i)=>{
    const [,r,base]=/^addiu (\w+),(\w+),0x[\da-f]+$/.exec(s)||[]
    if(!r||r===base||base==='sp')return false
    const store=new RegExp('^s[bhwdq] \\w+,(?:0x)?[\\da-f]+\\('+r+'\\)$')
    for(const op of ops.slice(i+1)){
      if(ends.test(op))return false
      if(store.test(op))return true
      if([r,base].includes(/^\S+ (\w+)/.exec(op)?.[1]))return false
    }
    return false
  })
}
module.exports=ops=>deadConstant(ops)||redundantMask(ops)||unfoldedAddress(ops)
