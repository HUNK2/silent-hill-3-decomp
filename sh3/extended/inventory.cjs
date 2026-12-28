// Read the original, hash-pinned ELF and stage archive from your disc image. The
// text of the original code is made from them here (disassemble.cjs). No instructions are
// constructed from comparisons or copied from the compiler to the reference.
const fs = require('node:fs')
const path = require('node:path')
const crypto = require('node:crypto')
const assert = require('node:assert/strict')
const {route} = require('../routing.cjs')
const {listing} = require('./disassemble.cjs')
const paths = require('../paths.cjs')
const report = path.resolve(__dirname,'../runs/parallel-03')
const base = path.resolve(__dirname,'../../ps2-baseline')
const sha = b=>crypto.createHash('sha256').update(b).digest('hex')
const hex = n=>n.toString(16).padStart(8,'0')
const num = s=>Number.parseInt(s,16)
const lines = b=>b.toString().trimEnd().split(/\r?\n/)
function pinned(root, filename, expected){
  const b=fs.readFileSync(path.join(root,filename))
  assert.equal(sha(b),expected,'Reference changed: '+filename)
  return b
}

// The main program, as it is on the disc.
function readProgram(){
  assert(fs.existsSync(paths.iso),'No disc image at '+paths.iso+'. See the README.')
  const fd=fs.openSync(paths.iso,'r'),read=(at,n)=>{const b=Buffer.alloc(n);assert.equal(fs.readSync(fd,b,0,n,at),n);return b}
  try{
    const volume=read(16*2048,2048),dir=read(volume.readUInt32LE(158)*2048,volume.readUInt32LE(166))
    const name=dir.indexOf('SLUS_206.22')
    assert(name>33,'This is not the US disc, SLUS-20622')
    const program=read(dir.readUInt32LE(name-31)*2048,dir.readUInt32LE(name-23))
    assert.equal(sha(program),'49b29e7a74522cc86e9ec442416e438ec013533472245fec3b01fbe622497809','Not the expected main program')
    return program
  }finally{fs.closeSync(fd)}
}

function readArchive(){
  const fd=fs.openSync(paths.iso,'r')
  const archive=Buffer.alloc(509952)
  try{
    assert.equal(fs.readSync(fd,archive,0,archive.length,51429*2048),archive.length)
  }finally{fs.closeSync(fd)}
  assert.equal(sha(archive),'6bca91716c886c62ba1617106a03536d1a2cab8fdd54a68cecc6f31bfb1793e3')
  const u=i=>archive.readUInt32LE(i)
  assert.equal(u(0xd8),40)
  const start=archive.length-u(0xdc), stages=new Map()
  for(let i=0;i<40;i++){
    const p=0xe0+16*i, pos=u(p), at=start+u(p+4), size=u(p+12)
    const name=archive.toString('ascii',pos,archive.indexOf(0,pos))
    const raw=archive.subarray(at,at+size)
    assert.equal(raw.length,size)
    if(name==='overlay/overlay_align.bin'){
      assert.equal(size,640)
      assert(raw.every(x=>!x))
      continue
    }
    assert.match(name,/^overlay\/[a-z0-9_]+\.bin$/)
    assert.equal(u(at),0x336f574d)
    assert.equal(name,'overlay/'+archive.toString('ascii',at+32,archive.indexOf(0,at+32)))
    const vma=u(at+8), textEnd=u(at+12)+64
    assert.equal(vma,0x01f6d600)
    assert.equal(textEnd+u(at+16),size)
    assert.equal(u(at+24),vma+size)
    const key=name.slice(8,-4)
    stages.set(key,{space:key,raw,offset:0,start:vma,limit:vma+textEnd,
      dataEnd:vma+size,memEnd:vma+size+u(at+20),functions:new Map()})
  }
  assert.equal(stages.size,39)
  return stages
}

function fromImage(image,addr,length){
  assert(Number.isInteger(length)&&length>0&&addr>=image.start&&addr+length<=image.dataEnd)
  const i=addr-image.start+image.offset
  const b=image.raw.subarray(i,i+length)
  assert.equal(b.length,length)
  return b
}

// A direct transfer to a different owned range can be a tail call to an
// adjacent or out-of-line function. Build separate linker placements without
// inventing bytes for the intervening addresses. Every owned word must map.
function sectionsFor(j){
  const starts=new Set([j.addr])
  const locations=new Set(j.spans.map(([a])=>a))
  for(const [a,b] of j.spans){
    const buf=fromImage(j.image,a,b-a)
    for(let i=0;i<buf.length;i+=4){
      const w=buf.readUInt32LE(i),dest=(w&0x03ffffff)*4
      if((w>>>26===2||w>>>26===3)&&locations.has(dest))starts.add(dest)
    }
  }
  if(j.lo!==j.addr&&!starts.has(j.lo))return []
  // A short unconditional tail jump following a leaf exit can sit in
  // the same Ghidra range as the called body. Require proof of its entry.
  if(!locations.has(j.addr) && !j.spans.some(([s,e])=>j.addr>s && j.addr<e))return []
  const sections=[]
  for(const [s,e] of j.spans){
    const cuts=[s,...[...starts].filter(a=>a>s&&a<e).sort((a,b)=>a-b),e]
    for(let i=0;i+1<cuts.length;i++){
      const a=cuts[i],b=cuts[i+1]
      if(starts.has(a))sections.push({addr:a,end:a,body:0})
      if(!sections.length)return []
      const p=sections.at(-1)
      p.body+=b-a
      p.end=b
    }
  }
  if(sections.length<=1)return []
  assert.equal(sections.reduce((s,p)=>s+p.body,0),j.bytes)
  for(const p of sections){
    if(p.end-p.addr!==p.body){
      // A hole may be an alignment gap, never a different inventoried body.
      for(const other of j.image.functions.values())if(other!==j&&other.spans.some(([a,b])=>a<p.end&&b>p.addr))return []
    }
    p.id=hex(p.addr)
    p.ref=fromImage(j.image,p.addr,p.end-p.addr)
  }
  return sections
}

// Two bodies the survey cut short: it missed the switch cases that are reached
// only through a jump table (003bf7d0 and 003bf8f0). The pinned survey stays as
// it was, and these are the full ranges.
const CORRECTED=new Map([
  ['001b7bd0',{survey:'001b7bd0-001b7c37,001b7d44-001b7d63',range:['001b7bd0','001b7d63'],bytes:404}],
  ['001bdae0',{survey:'001bdae0-001bdb6b,001bdd84-001bddaf',range:['001bdae0','001bddaf'],bytes:720}],
])

// Noncontiguous Ghidra bodies are compared as a physical span, including
// the holes. Only the original owned ranges can earn progress credit.
function catalog({includePointers=true}={}){
  const raw=readProgram()
  const header=raw.readUInt32LE(28),field=i=>raw.readUInt32LE(header+i)
  assert.equal(field(0),1)
  const main={space:'main',raw,offset:field(4),start:field(8),limit:field(8)+field(16),
    dataEnd:field(8)+field(16),memEnd:field(8)+field(20),functions:new Map()}
  assert.equal(main.start,0x100000)
  assert.equal(main.offset,1408)
  const baseline=lines(pinned(base,'functions.csv','e153d89eef6fc8cadb1a7c6055536618a7f145807f58a17ed3b37c69a6493473')).slice(1)
  const bounds=lines(pinned(report,'boundaries.tsv','6bf719b404ff6de743de7f8f55c7db211ab578ffded3479c56a1243c161692d2')).slice(1)
  const splits=new Set(lines(pinned(report,'split-functions.txt','e63864c0df56491d6e1529dc843b1698d92706e4dcaa5edd2dc1c331f05d7bb5')))
  assert.equal(splits.size,442)
  assert.equal(baseline.length,bounds.length)
  const stages=readArchive(), all=new Map(), known=new Set()
  // Additional entry points from cross-module references and unowned code.
  // Keep their accounting separate from the original 8,440-function survey.
  const found={...main,space:'found',functions:new Map()}
  const register=(image,id,bytes,ranges)=>{
    assert.match(id,/^[0-9a-f]{8}$/)
    const addr=num(id),space=image.space
    assert(!image.functions.has(id))
    const spans=ranges.map(([s,e])=>[num(s),num(e)+1])
    assert.equal(spans.reduce((n,[s,e])=>n+e-s,0),bytes)
    let prior=0
    for(const [s,e] of spans){
      assert(s%4===0 && e%4===0 && s>=image.start && s>=prior && s<e && e<=image.limit)
      prior=e
    }
    const lo=spans[0][0],end=spans.at(-1)[1]
    const key=(image===main?(splits.has(id)?'split':'main'):space)+'-'+id
    const j={id,key,space,image,bytes,addr,spans,lo,end,tier:route(bytes),reason:'',span:end-lo}
    if(lo!==addr)j.reason='nonleading-entry'
    assert(spans.some(([s,e])=>addr>=s && addr<e))
    image.functions.set(id,j)
    if(image===main)known.add(id)
    if(!key.startsWith('main-'))all.set(key,j)
  }
  for(let k=0;k<baseline.length;k++){
    const [addr,,bytes,ranges]=baseline[k].split(',')
    const [id,n,spans]=bounds[k].split('\t')
    assert.equal('0x'+id,addr)
    assert.equal(n,bytes)
    const pairs=spans.split(',').map(p=>p.split('-'))
    assert.equal(pairs.length,+ranges)
    const whole=CORRECTED.get(id)
    if(whole){
      assert.equal(spans,whole.survey)
      register(main,id,whole.bytes,[whole.range])
    }else register(main,id,+n,pairs)
  }
  const digest=crypto.createHash('sha256')
  for(const space of [...stages.keys()].sort((a,b)=>a.localeCompare(b,'en'))){
    const image=stages.get(space)
    const data=fs.readFileSync(path.join(report,'stages',space+'.jsonl'))
    digest.update(data)
    for(const row of lines(data).map(s=>JSON.parse(s))){
      assert.equal(row.stage,space)
      register(image,row.id,row.bytes,row.ranges)
    }
  }
  assert.equal(digest.digest('hex'),'cd8984cf4e8b5f1930cac5686cf085bdc5bb1bdcf2a1359a3e64bb60ffab8191')
  const initial=lines(pinned(report,'orphan-analysis.jsonl','51a11aa6406c2d2b4e09c5af8f6acb61f59715280bee6f69218eee137d9101f9')).map(s=>JSON.parse(s))
  const extra=new Map(initial.map(row=>[row.id,row]))
  if(includePointers){
    const callbacks=lines(pinned(report,'pointers/orphan-analysis.jsonl','8854f7b2773a3b6fb04b296fe4243b5fc6d82749bb859541d350a5b624744c4b'))
    let retained=0
    for(const line of callbacks){
      const row=JSON.parse(line)
      if(extra.has(row.id)){
        const previous=extra.get(row.id)
        assert.deepEqual(row.ranges,previous.ranges)
        retained++
      }else{
        assert(['address-taken','table-pointer','callback-target'].includes(row.reason))
        extra.set(row.id,row)
      }
    }
    assert.equal(retained,initial.length)
    const rest=lines(pinned(report,'residual/orphan-analysis.jsonl','4b1ff80535ea76be496bf003d59eee3cfedf33a33b7ecc8435cbb77275130e08'))
    let additions=0
    for(const line of rest){
      const row=JSON.parse(line)
      if(extra.has(row.id)){
        const previous=extra.get(row.id)
        assert.deepEqual(row.ranges,previous.ranges)
        continue
      }
      // Exception trampolines can fall through to other handlers after a
      // trap. Retain that evidence separately, pending proven boundaries.
      if(row.reason.startsWith('exception'))continue
      assert(['complete-gap','tail-stub','idle-loop'].includes(row.reason))
      extra.set(row.id,row)
      additions++
    }
    assert.equal(additions,8)
    // Found on 28 December 2026 in the bytes no survey entry covered.
    // Each row states its evidence.
    const missed=lines(pinned(report,'missed/orphan-analysis.jsonl','6f15a0a6a60916edb0f2ce5d15cb5bca277636cf1b9202f2915313424041447f')).map(s=>JSON.parse(s))
    assert.equal(missed.length,28)
    for(const row of missed){
      assert.equal(row.reason,'missed-function')
      // The one repeat is the ExitThread stub whose boundary was unproven.
      assert(!extra.has(row.id)||row.id==='001001d0')
      extra.set(row.id,row)
    }
  }
  for(const row of extra.values()){
    // This fragment was parsed out of a data table and ends in a bad instruction.
    if(row.id==='0034a340')continue
    // A syscall followed by two NOPs falls through into another routine in
    // the decompiler. Keep the pointer evidence, pending a proven boundary.
    // The missed-function row supplies it: ExitThread never returns.
    if(row.id==='001001d0'&&row.reason!=='missed-function')continue
    assert(!main.functions.has(row.id))
    register(found,row.id,row.bytes,row.ranges)
    const j=found.functions.get(row.id)
    j.evidence=row.reason
    known.add(j.id)
  }
  const originalBytes=new Set()
  for(const j of main.functions.values())
    for(const [a,b] of j.spans)for(let p=a;p<b;p+=4)originalBytes.add(p)
  for(const j of found.functions.values()){
    for(const [a,b] of j.spans)for(let p=a;p<b;p+=4)assert(!originalBytes.has(p),'Duplicate main credit')
    for(let p=j.lo;p<j.end;p+=4)if(originalBytes.has(p))j.reason='other-body-in-span'
  }
  for(const image of [main,found,...stages.values()]){
    const pieces=[...image.functions.values()].flatMap(j=>j.spans.map(([s,e])=>({s,e,j}))).sort((a,b)=>a.s-b.s)
    let last=0,owner
    for(const {s,e,j} of pieces){
      assert(s>=last,'Overlapping function ranges')
      if(owner && owner!==j && s<owner.end)owner.reason='other-body-in-span'
      if(s>j.lo && owner && owner!==j)j.reason='other-body-in-span'
      last=e;owner=j
    }
    image.known=new Set([...known,...image.functions.keys()])
    if(image===main||image===found)image.known.add('01f6d680') // shared stage entry point
  }
  for(const j of all.values()){
    j.sections=sectionsFor(j)
    if(j.sections.length && j.reason){j.unitOnly=true;j.reason=''}
    if(j.reason)continue
    j.ref=fromImage(j.image,j.lo,j.span)
    // The text is only made when a check asks for it.
    let ops
    Object.defineProperty(j,'ops',{enumerable:true,get:()=>ops??=listing(j.ref,j.lo,j.spans,j.space!=='main')})
    // The original overlays provide cross-module calls that an isolated ELF
    // import could not have discovered. Check both Ghidra and the disc word.
    if(j.image!==main){
      for(const [s,e] of j.spans)for(let a=s;a<e;a+=4){
        const w=j.ref.readUInt32LE(a-j.lo)
        if((w>>>26)!==2&&(w>>>26)!==3)continue
        const to=(w&0x03ffffff)*4
        if(to>=main.start&&to<0x0034ab60)j.image.known.add(hex(to))
      }
    }
  }
  return {main,stages,all,known,found}
}
module.exports={catalog,sha,fromImage,hex,report,base}

