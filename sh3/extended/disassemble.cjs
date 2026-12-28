// Turns the game's instruction words into text, in the style Ghidra writes them.
// The checks look for certain instructions in the original code. This makes that
// text from your own copy of the game, so the project does not have to contain it.
const R='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp s8 ra'.split(' ')
const COP0='Index Random EntryLo0 EntryLo1 Context PageMask Wired Reserved7 BadVAddr Count EntryHi Compare Status Cause EPC PRId Config LLAddr WatchLo WatchHi XContext Reserved21 Reserved22 BadPAddr Debug Perf Reserved26 Reserved27 TagLo TagHi ErrorEPC Reserved31'.split(' ')
const hx=n=>n<0?'-0x'+(-n).toString(16):'0x'+n.toString(16),ad=n=>'0x'+(n>>>0).toString(16).padStart(8,'0')
const at=(list,o={})=>{list.split(' ').forEach((v,i)=>{if(v!=='-')o[i]=v});return o}
const IMM=at('- - - - - - - - addi addiu slti sltiu andi ori xori lui')
const MEM={0x1a:'ldl',0x1b:'ldr',0x1e:'lq',0x1f:'sq',0x20:'lb',0x21:'lh',0x22:'lwl',0x23:'lw',0x24:'lbu',0x25:'lhu',0x26:'lwr',0x27:'lwu',0x28:'sb',0x29:'sh',0x2a:'swl',0x2b:'sw',0x2c:'sdl',0x2d:'sdr',0x2e:'swr',0x37:'ld',0x3f:'sd'}
const SPECIAL={0x0a:'movz',0x0b:'movn',0x20:'add',0x21:'addu',0x22:'sub',0x23:'subu',0x24:'and',0x25:'or',0x26:'xor',0x27:'nor',0x2a:'slt',0x2b:'sltu',0x2c:'dadd',0x2d:'daddu',0x2e:'dsub',0x2f:'dsubu'}
const SHIFT={0:'sll',2:'srl',3:'sra',0x38:'dsll',0x3a:'dsrl',0x3b:'dsra',0x3c:'dsll32',0x3e:'dsrl32',0x3f:'dsra32'},SHIFTV={4:'sllv',6:'srlv',7:'srav',0x14:'dsllv',0x16:'dsrlv',0x17:'dsrav'}
const MMI0=at('paddw psubw pcgtw pmaxw paddh psubh pcgth pmaxh paddb psubb pcgtb - - - - - paddsw psubsw pextlw ppacw paddsh psubsh pextlh ppach paddsb psubsb pextlb ppacb - - pext5 ppac5')
const MMI1=at('- pabsw pceqw pminw padsbh pabsh pceqh pminh - - pceqb - - - - - padduw psubuw pextuw - padduh psubuh pextuh - paddub psubub pextub qfsrv')
const MMI2=at('pmaddw - psllvw psrlvw pmsubw - - - pmfhi pmflo pinth - pmultw pdivw pcpyld - pmaddh phmadh pand pxor pmsubh phmsbh - - - - pexeh prevh pmulth pdivbw pexew prot3w')
const MMI3=at('pmadduw - - psravw - - - - pmthi pmtlo pinteh - pmultuw pdivuw pcpyud - - - por pnor - - - - - - pexch pcpyh - - pexcw')
const PSHIFT={0x34:'psllh',0x36:'psrlh',0x37:'psrah',0x3c:'psllw',0x3e:'psrlw',0x3f:'psraw'}
const FPU={0:'add',1:'sub',2:'mul',3:'div',0x18:'adda',0x19:'suba',0x1a:'mula',0x1c:'madd',0x1d:'msub',0x1e:'madda',0x1f:'msuba',0x28:'max',0x29:'min',0x30:'c.f',0x32:'c.eq',0x34:'c.lt',0x36:'c.le'}
const CACHE={0:'IXLTG',1:'IXLDT',2:'BXLBT',4:'IXSTG',5:'IXSDT',6:'BXSBT',7:'IXIN',0xa:'BHINBT',0xb:'IHIN',0xc:'BFH',0xe:'IFL',0x10:'DXLTG',0x11:'DXLDT',0x12:'DXSTG',0x13:'DXSDT',0x14:'DXWBIN',0x16:'DXIN',0x18:'DHWBIN',0x1a:'DHIN',0x1c:'DHWOIN'}
const V1='vadd vsub vmadd vmsub vmax vminibc vmul'.split(' '),V1Q={0x1c:'vmulq',0x20:'vaddq',0x21:'vmaddq',0x24:'vsubq',0x25:'vmsubq'},V1I={0x1d:'vmaxi',0x1e:'vmuli',0x1f:'vminii',0x22:'vaddi',0x23:'vmaddi',0x26:'vsubi',0x27:'vmsubi'}
const V1F={0x28:'vadd',0x29:'vmadd',0x2a:'vmul',0x2b:'vmax',0x2c:'vsub',0x2d:'vmsub',0x2e:'vopmsub',0x2f:'vmini'}
const V2={0:'vadda',1:'vsuba',2:'vmadda',3:'vmsuba',6:'vmula'},V2F={0x28:'vadda',0x29:'vmadda',0x2a:'vmula',0x2c:'vsuba',0x2d:'vmsuba',0x2e:'vopmula'}

function one(a,w){
  const op=w>>>26,rs=w>>>21&31,rt=w>>>16&31,rd=w>>>11&31,sa=w>>>6&31,fn=w&63,imm=w<<16>>16
  const to=ad(a+4+imm*4),mem=n=>n+','+hx(imm)+'('+R[rs]+')',f=n=>'f'+n
  if(w===0)return 'nop'
  if(op===0){
    if(SPECIAL[fn]&&!sa){
      const n=SPECIAL[fn]
      if((n==='or'||n==='daddu')&&!rt)return 'move '+R[rd]+','+R[rs]
      return n+' '+R[rd]+','+R[rs]+','+R[rt]
    }
    if(SHIFT[fn])return SHIFT[fn]+' '+R[rd]+','+R[rt]+','+hx(sa)
    if(SHIFTV[fn])return SHIFTV[fn]+' '+R[rd]+','+R[rt]+','+R[rs]
    switch(fn){
      case 8:return 'jr '+R[rs]
      case 9:return 'jalr '+(rd===31?'':R[rd]+',')+R[rs]
      case 0xc:return 'syscall '+hx(w>>>6&0xfffff)
      case 0xd:{const c=w>>>16&0x3ff,d=w>>>6&0x3ff;return 'break '+(c?hx(c)+','+hx(d):hx(d))}
      case 0xf:return 'sync '+hx(sa)
      case 0x10:return 'mfhi '+R[rd]
      case 0x11:return (rs?'mthi '+R[rs]:'clear hi')
      case 0x12:return 'mflo '+R[rd]
      case 0x13:return (rs?'mtlo '+R[rs]:'clear lo')
      case 0x18:case 0x19:return (fn&1?'multu ':'mult ')+(rd?R[rd]+',':'')+R[rs]+','+R[rt]
      case 0x1a:case 0x1b:return (fn&1?'divu ':'div ')+R[rs]+','+R[rt]
      case 0x28:return 'mfsa '+R[rd]
      case 0x29:return 'mtsa '+R[rs]
    }
    return
  }
  if(op===1){
    const n={0:'bltz',1:'bgez',2:'bltzl',3:'bgezl',0x10:'bltzal',0x11:'bgezal',0x12:'bltzall',0x13:'bgezall'}[rt]
    if(n)return n+' '+R[rs]+','+to
    if(rt===0x18||rt===0x19)return (rt&1?'mtsah ':'mtsab ')+R[rs]+','+hx(w&0xffff)
    return
  }
  if(op===2||op===3)return (op&1?'jal ':'j ')+ad((a+4&0xf0000000)+(w&0x3ffffff)*4)
  if(op===4&&!rs&&!rt)return 'b '+to
  if(op===5||op===4||op===0x14||op===0x15){
    const l=op>5?'l':'',ne=op&1
    return (ne?'bne':'beq')+l+' '+R[rs]+','+R[rt]+','+to
  }
  if(op===6||op===7||op===0x16||op===0x17)return (op&1?'bgtz':'blez')+(op>7?'l':'')+' '+R[rs]+','+to
  if(op===0xf)return 'lui '+R[rt]+','+hx(w&0xffff)
  if(op===9&&!rs)return 'li '+R[rt]+','+hx(imm)
  if(IMM[op])return IMM[op]+' '+R[rt]+','+R[rs]+','+hx(op>=0xc?w&0xffff:imm)
  if(op===0x18||op===0x19)return (op&1?'daddiu ':'daddi ')+R[rt]+','+R[rs]+','+hx(imm)
  if(MEM[op])return MEM[op]+' '+mem(R[rt])
  if(op===0x31||op===0x39)return (op===0x31?'lwc1 ':'swc1 ')+mem(f(rt))
  if(op===0x36||op===0x3e)return (op===0x36?'lqc2 ':'sqc2 ')+mem('vf'+rt)
  if(op===0x2f)return 'cache '+(CACHE[rt]||hx(rt))+','+mem('').slice(1)
  if(op===0x33)return 'pref '+hx(rt)+','+mem('').slice(1)
  if(op===0x10){
    if(rs===0)return 'mfc0 '+R[rt]+','+COP0[rd]
    if(rs===4)return 'mtc0 '+R[rt]+','+COP0[rd]
    if(rs===16)return {1:'tlbr',2:'tlbwi',6:'tlbwr',8:'tlbp',0x18:'eret',0x38:'ei',0x39:'di'}[fn]
    return
  }
  if(op===0x11){
    if(rs===4&&!rt)return 'clear '+f(rd)
    if(rs===0||rs===4)return (rs?'mtc1 ':'mfc1 ')+R[rt]+','+f(rd)
    if(rs===2||rs===6)return (rs===6?'ctc1 ':'cfc1 ')+R[rt]+','+f(rd)
    if(rs===8)return ['bc1f','bc1t','bc1fl','bc1tl'][rt]+' '+to
    if(rs===20)return fn===0x20?'cvt.s.W '+f(sa)+','+f(rd):undefined
    if(rs!==16)return
    if(fn===4)return 'sqrt.S '+f(sa)+','+f(rt)
    if(fn>=5&&fn<=7)return ['abs','mov','neg'][fn-5]+'.S '+f(sa)+','+f(rd)
    if(fn===0x24)return 'cvt.w.S '+f(sa)+','+f(rd)
    if(FPU[fn])return FPU[fn]+'.S '+(fn>=0x18&&fn<=0x1b||fn===0x1e||fn===0x1f||fn>=0x30?'':f(sa)+',')+f(rd)+','+f(rt)
    return
  }
  if(op===0x12)return vu(w,rs,rt,rd,sa,fn)
  if(op===0x1c){
    const three=n=>n+' '+R[rd]+','+R[rs]+','+R[rt],t={8:MMI0,0x28:MMI1,9:MMI2,0x29:MMI3}[fn]
    if(t){
      const n=t[sa];if(!n)return
      if(!rt&&(n==='por'||/^paddu?[wbh]$/.test(n)))return rs?'moveq '+R[rd]+','+R[rs]:'clear '+R[rd]
      if(/^(pexch|pexcw|pexeh|pexew|pcpyh|prevh|prot3w|pabsw|pabsh|pext5|ppac5)$/.test(n))return n+' '+R[rd]+','+R[rt]
      return three(n)
    }
    if(PSHIFT[fn])return PSHIFT[fn]+' '+R[rd]+','+R[rt]+','+hx(sa)
    const product=n=>n+' '+(rd?R[rd]+',':'')+R[rs]+','+R[rt]
    switch(fn){
      case 0:return product('madd')
      case 1:return product('maddu')
      case 4:return 'plzcw '+R[rd]+','+R[rs]
      case 0x10:return 'mfhi1 '+R[rd]
      case 0x11:return rs?'mthi1 '+R[rs]:'clear hi1'
      case 0x12:return 'mflo1 '+R[rd]
      case 0x13:return rs?'mtlo1 '+R[rs]:'clear lo1'
      case 0x18:return product('mult1')
      case 0x19:return product('multu1')
      case 0x1a:case 0x1b:return (fn&1?'divu1 ':'div1 ')+R[rs]+','+R[rt]
      case 0x30:return 'pmfhl.'+['lw','uw','slw','lh','sh'][sa]+' '+R[rd]
    }
  }
}
// Vector unit instructions.
function vu(w,rs,rt,rd,sa,fn){
  const V=n=>'vf'+n,mask=['x','y','z','w'].filter((_,i)=>w>>>24-i&1).join(''),bc='xyzw'
  if(rs===1||rs===5)return (rs===1?'qmfc2':'qmtc2')+(w&1?'.I ':' ')+R[rt]+','+V(rd)
  if(rs===2||rs===6)return (rs===2?'cfc2':'ctc2')+(w&1?'.I ':' ')+R[rt]+','+(rd<16?'vi'+rd:'vc'+(rd-16))
  if(!(rs&16))return
  if(fn<0x1c)return V1[fn>>2]+bc[fn&3]+'.'+mask+' '+[sa,rd,rt].map(V)
  if(V1Q[fn])return V1Q[fn]+'.'+mask+' '+V(sa)+','+V(rd)+',Q'
  if(V1I[fn])return V1I[fn]+'.'+mask+' '+V(sa)+','+V(rd)+',I'
  if(V1F[fn])return V1F[fn]+'.'+mask+' '+[sa,rd,rt].map(V)
  if(fn===0x38)return 'vcallms '+hx((w>>>6&0x7fff)*8)
  if(fn<0x3c)return
  const n=sa<<2|w&3
  if(n<0x10||n>=0x18&&n<0x1c)return V2[n>>2]+bc[n&3]+'.'+mask+' ACC,'+V(rd)+','+V(rt)
  if(n<0x18)return (n<0x14?'vitof':'vftoi')+[0,4,12,15][n&3]+'.'+mask+' '+V(rt)+','+V(rd)
  if(n===0x28)return 'vadda.'+mask+' ACC '+V(rt)+' '+V(rd)
  if(V2F[n])return V2F[n]+'.'+mask+' ACC,'+V(rd)+','+V(rt)
  switch(n){
    case 0x1d:return 'vabs.'+mask+' '+V(rt)+','+V(rd)
    case 0x1f:return 'vclipw.'+mask+' '+V(rd)+','+V(rt)
    case 0x2f:return 'vnop'
    case 0x30:return 'vmove.'+mask+' '+V(rt)+','+V(rd)
    case 0x31:return 'vmr32.'+mask+' '+V(rt)+','+V(rd)
    case 0x38:return 'vdiv Q,'+V(rd)+bc[w>>>21&3]+','+V(rt)+bc[w>>>23&3]
    case 0x39:return 'vsqrt Q,'+V(rt)+bc[w>>>23&3]
    case 0x3a:return 'vrsqrt Q,'+V(rd)+','+V(rt)
    case 0x3b:return 'vwaitq'
    case 0x3d:return 'vmfir.'+mask+' '+V(rt)+',vi'+rd
  }
}
// Does the instruction after this one run before the jump?
const delayed=w=>{const op=w>>>26,rt=w>>>16&31;return op===0&&((w&63)===8||(w&63)===9)&&w!==0||op===1&&rt<0x18||op>=2&&op<=7||op>=0x14&&op<=0x17||op===0x11&&(w>>>21&31)===8}
// The text of a run of words. A leading _ marks the word after a jump. Words that
// lie between a function's own ranges are marked as a gap.
function listing(bytes,lo,spans,plainGaps){
  const out=[];let before=0
  for(let i=0;i<bytes.length;i+=4){
    const a=lo+i,w=bytes.readUInt32LE(i),text=(i&&delayed(before)?'_':'')+(one(a,w)??'unknown 0x'+w.toString(16))
    out.push(spans.some(([s,e])=>a>=s&&a<e)?text:'[gap] '+(plainGaps?w===0?'nop':'unassigned':text));before=w
  }
  return out
}
module.exports={one,listing}
