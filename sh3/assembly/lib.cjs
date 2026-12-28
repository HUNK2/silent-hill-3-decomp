// Shared parts of the assembly track. Reads the pinned original and the pinned
// assembler of the existing verifier, and changes neither.
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict')
const {getTarget}=require('../extended/compilers.cjs')
const os=require('node:os'),{spawnSync}=require('node:child_process')
const {sha,hex,fromImage}=require('../extended/inventory.cjs')
const src=path.join(__dirname,'src'),temporary=path.join(__dirname,'temporary')
// The assembler already pinned for the GCC 2.9 profile.
const exe=path.resolve(__dirname,'../tools/ee-gcc/ee-as.exe')
const assembler='5ae3c981bb4e105bd1edfc48c11f15a932dbbf4680be46edc46c55a869885f9e'
function assemble(text){
  assert.equal(sha(fs.readFileSync(exe)),assembler,'Unexpected assembler digest')
  const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sh3-asm-'))
  try{
    fs.writeFileSync(path.join(dir,'f.s'),text)
    const q=spawnSync(exe,['-G0','-EL','-o','f.o','f.s'],{cwd:dir,windowsHide:true,encoding:'utf8',timeout:30000,env:{SystemRoot:process.env.SystemRoot,WINDIR:process.env.WINDIR,TEMP:dir,TMP:dir}})
    if(q.error)throw q.error
    assert.equal(q.status,0,q.stdout+q.stderr)
    return fs.readFileSync(path.join(dir,'f.o'))
  }finally{fs.rmSync(dir,{recursive:true,force:true})}
}
const DIRECTIVE=/^\.(text|globl|ent|end|align)\b|^\.set\s+(noreorder|noat|nomacro)$/
// Register names, as the SDK's regdef.h gave them. The assembler takes numbers.
const NAMES='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp s8 ra'.split(' ')
const numbers=s=>s.replace(/\$(zero|[a-z][a-z0-9])\b/g,(x,r)=>NAMES.includes(r)?'$'+NAMES.indexOf(r):x)
const strip=s=>s.replace(/\r/g,'').replace(/\/\*[\s\S]*?\*\//g,m=>m.replace(/[^\n]/g,' ')).replace(/#.*$/gm,'')

// The one exception to the rule below, allowed by the user on 28 December 2026: a
// 16-byte constant stored among the code. It needs a D_ label that states its
// address, and the same source must load it with LUI, ADDIU and LQ in a row.
// link() checks that the label really lands on that address. One per source.
const CONSTANT=/^D_([0-9a-f]{8}):\n\t\.word 0x[0-9a-f]{8}, 0x[0-9a-f]{8}, 0x[0-9a-f]{8}, 0x[0-9a-f]{8}$/m
function withoutConstant(s){
  const m=CONSTANT.exec(s)
  if(!m)return s
  const d='D_'+m[1],rest=s.replace(CONSTANT,'')
  assert.equal(Number.parseInt(m[1],16)%16,0,'Constant not aligned: '+d)
  const code=rest.split('\n').map(l=>l.trim()).filter(Boolean).join('\n')
  const load=new RegExp('^lui (\\$\\w+), %hi\\('+d+'\\)\\naddiu \\1, \\1, %lo\\('+d+'\\)\\nlq \\$\\w+, 0x0\\(\\1\\)$','m')
  assert(load.test(code),'Constant is never loaded: '+d)
  return rest
}
// Only labels, instructions and the few layout directives above. Anything that
// could emit bytes without naming an instruction is refused.
function check(text){
  assert(/^[\x09\x0a\x0d\x20-\x7e]*$/.test(text),'Plain ASCII only')
  for(let line of withoutConstant(strip(text)).split('\n')){
    line=line.trim().replace(/^[.\w]+:\s*/,'')
    if(!line)continue
    assert(!/[;"\\]/.test(line),'One plain instruction per line: '+line)
    if(line[0]==='.')assert(DIRECTIVE.test(line),'Directive not allowed: '+line)
    else assert(/^[a-z][\w.]*(\s|$)/.test(line),'Not an instruction: '+line)
    assert(!/^(\.align)\s+([3-9]|\d\d)/.test(line),'Alignment would add padding')
  }
}
// Names state their own address: FUN_00123456, D_00123456 or DAT_00123456.
function address(name){
  const m=/^(?:FUN|D|DAT)_([0-9a-f]{8})$/.exec(name)
  assert(m,'Unknown symbol '+name)
  return Number.parseInt(m[1],16)
}
function parse(o){
  assert.equal(o.readUInt32BE(0),0x7f454c46);assert.equal(o[5],1)
  const at=o.readUInt32LE(32),size=o.readUInt16LE(46),n=o.readUInt16LE(48)
  const s=Array.from({length:n},(_,i)=>{const p=at+i*size,u=k=>o.readUInt32LE(p+k*4);return {name:u(0),type:u(1),flags:u(2),off:u(4),size:u(5),link:u(6),info:u(7)}})
  const str=(t,i)=>{const p=s[t].off+i;return o.toString('latin1',p,o.indexOf(0,p))}
  const names=s.map(x=>str(o.readUInt16LE(50),x.name))
  const t=names.indexOf('.text');assert(t>0)
  s.forEach((x,i)=>assert(i===t||!(x.flags&2)||!x.size||/^\.(reginfo|mdebug)/.test(names[i]),'Unexpected section '+names[i]))
  const st=s.findIndex(x=>x.type===2),sym=[]
  for(let p=s[st].off;p<s[st].off+s[st].size;p+=16)sym.push({name:str(s[st].link,o.readUInt32LE(p)),value:o.readUInt32LE(p+4),shndx:o.readUInt16LE(p+14)})
  const rel=[]
  s.forEach(x=>{assert(!(x.type===4&&x.info===t&&x.size),'Unexpected relocation form')
    if(x.type===9&&x.info===t)for(let p=x.off;p<x.off+x.size;p+=8){const i=o.readUInt32LE(p+4);rel.push({at:o.readUInt32LE(p),type:i&255,sym:sym[i>>>8]})}})
  return {text:Buffer.from(o.subarray(s[t].off,s[t].off+s[t].size)),rel,sym,t}
}
function link(o,base){
  const {text,rel,sym,t}=parse(o),bindings={}
  for(const s of sym)if(s.shndx===t&&/^(FUN|D|DAT)_/.test(s.name))assert.equal(base+s.value,address(s.name),'Label not at its address: '+s.name)
  const value=s=>{if(s.shndx===t)return base+s.value;if(s.shndx===0xfff1)return s.value;assert.equal(s.shndx,0,'Unexpected symbol '+s.name);return bindings[s.name]=address(s.name)}
  rel.forEach((r,i)=>{
    const w=text.readUInt32LE(r.at),v=value(r.sym),simm=x=>(x&0xffff)<<16>>16
    if(r.type===4){const x=(v+((w&0x3ffffff)<<2))>>>0;assert(!(x&3)&&((x^(base+r.at+4))>>>28)===0);text.writeUInt32LE(((w&0xfc000000)|((x>>>2)&0x3ffffff))>>>0,r.at)}
    else if(r.type===5){const lo=rel.slice(i+1).find(q=>q.type===6&&q.sym===r.sym);assert(lo,'%hi without %lo: '+r.sym.name)
      const x=v+((w&0xffff)<<16)+simm(lo.word??=text.readUInt32LE(lo.at));text.writeUInt32LE(((w&0xffff0000)|(((x+0x8000)>>>16)&0xffff))>>>0,r.at)}
    else if(r.type===6){r.word??=w;text.writeUInt32LE(((w&0xffff0000)|((v+simm(r.word))&0xffff))>>>0,r.at)}
    else assert.fail('Relocation type '+r.type)
  })
  return {text,bindings}
}
// Assembler padding after the function may only be zero.
function trim(text,size){
  assert(text.length>=size&&text.length-size<16&&text.subarray(size).every(x=>!x),`Size ${text.length}, expected ${size}`)
  return text.subarray(0,size)
}
// A function can own separate address ranges. Each one is assembled and placed on
// its own, after a line reading "/* PART 0xADDRESS */". A single unowned word
// between two ranges is alignment and is kept with them.
function parts(j){
  const out=[]
  for(const [a,b] of [...j.spans].sort((x,y)=>x[0]-y[0])){
    if(out.length&&a-out.at(-1)[1]<=4)out.at(-1)[1]=b
    else out.push([a,b])
  }
  return out
}
function build(key,text){
  const j=getTarget(key);check(text)
  assert(strip(text).includes('FUN_'+hex(j.addr)+':'),'Missing entry label')
  const list=parts(j),chunks=text.replace(/\r/g,'').split(/^\/\* PART 0x([0-9a-f]{8}) \*\/$/m)
  const bodies=chunks.length===1?[[list[0][0],chunks[0]]]:chunks.slice(1).reduce((r,x,k)=>(k%2?r.at(-1).push(x):r.push([Number.parseInt(x,16)]),r),[])
  assert(chunks.length===1||!strip(chunks[0]).trim(),'Code before the first part')
  assert.deepEqual(bodies.map(p=>p[0]),list.map(p=>p[0]),'Every owned range needs its own part')
  // The checker, never the source, leaves the unowned space between two parts,
  // so that a branch from one part to another keeps its distance.
  const gap=n=>n?'\n\t.space '+(list[n][0]-list[n-1][1])+'\n':''
  const whole=bodies.map((p,n)=>gap(n)+numbers(strip(p[1]))).join('\n')
  const base=list[0][0],{text:raw,bindings}=link(assemble(whole),base),code=trim(raw,list.at(-1)[1]-base)
  const differences=[],refs=[],words=[]
  list.forEach(([a,b],n)=>{
    if(n)assert(code.subarray(list[n-1][1]-base,a-base).every(x=>!x),'Code outside the owned ranges')
    const ref=Buffer.from(fromImage(j.image,a,b-a)),out=code.subarray(a-base,b-base);refs.push(ref)
    let same=true
    for(let i=0;i<out.length;i+=4)words.push([a+i,out.readUInt32LE(i)])
    for(let i=0;i<ref.length;i+=4)if(ref.readUInt32LE(i)!==out.readUInt32LE(i)){same=false;differences.push(hex(a+i)+' '+hex(ref.readUInt32LE(i))+' got '+hex(out.readUInt32LE(i)))}
    assert.equal(ref.equals(out),same)
  })
  return {j,parts:list,words,exact:!differences.length,differences,bindings,reference:sha(Buffer.concat(refs)),source:sha(Buffer.from(text)),assembler}
}
module.exports={src,temporary,check,strip,build,parts,link,parse,address,getTarget,sha,hex}
