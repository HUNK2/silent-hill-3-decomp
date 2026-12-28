// This verifier operates in its own workspace. The default queue and receipts
// are never inputs to a byte comparison here. The independent reference is
// the pinned PS2 executable or a named, bounds-checked stage from the disc.
const fs=require('node:fs')
const path=require('node:path')
const assert=require('node:assert/strict')
const {spawnSync}=require('node:child_process')
const {catalog,sha,fromImage,hex}=require('./inventory.cjs')
const {listing}=require('./disassemble.cjs')
const {link,linkerSHA256,parse}=require('./mips-link.cjs')
const {linkUnit}=require('./unit-link.cjs')
const hardware=require('./hardware.cjs')
const {main,stages,all,found}=catalog()
const compiler='c894c769efbce7938f7c334ee408e6e3c1fae2da033e02cbdecfe9f88210f236'
const exe=require('../paths.cjs').mwcc
const work=path.join(__dirname,'work')
const tmp=path.join(__dirname,'../tmp')
const original=id=>path.join(__dirname,'../work',id)
const folder=j=>path.join(work,j.key)
const exists=fs.existsSync
const get=p=>fs.readFileSync(p,'utf8')
function getTarget(key){
  const j=all.get(key)
  if(j){
    assert(!j.reason,'Manual boundary review required for '+j.key+' ('+j.reason+')')
    return j
  }
  // Ordinary main functions may only use this queue when the existing
  // workflow has deferred them. No double counting of existing claims.
  assert(/^main-[0-9a-f]{8}$/.test(key),'Unknown target '+key)
  const id=key.slice(5), r=main.functions.get(id)
  assert(r && key===r.key && r.bytes===r.span && r.lo===r.addr,'Not a simple main function')
  const ref=fromImage(main,r.addr,r.span)
  return {...r,ops:listing(ref,r.addr,r.spans),ref}
}

function bridgeFree(j){
  if(!j.key.startsWith('main-'))return true
  const p=original(j.id)
  return exists(path.join(p,'deferred.txt')) && !exists(path.join(p,'owner')) && !exists(path.join(p,'match.json'))
}

function flagsFor(j,options,linked,source){
  const ctx=linked==='unit'&&source&&options.some(s=>s.startsWith('--ps2-'))?expectedFor(j,linked,source):[]
  if(source&&options.some(s=>s.startsWith('--ps2-')))hardware.prepare(j,options,'mwcc',linked,source,ctx)
  options=hardware.selection(j,options,'mwcc',ctx).normal
  assert(Array.isArray(options) && options.every(x=>['--O0','--O1','--O2','--div-check','--no-peephole'].includes(x)) && new Set(options).size===options.length)
  const opt=options.filter(x=>x.startsWith('--O'))
  assert(opt.length<=1,'Choose one optimization level')
  const opts=['-c',opt.length?opt[0].slice(1)+',p':'-O3,p','-sym=off,noelf','-sdatathreshold','0','-cwd','source']
  if(options.includes('--no-peephole')){
    // Like the divide check, this needs its own trace in the target. Every
    // known example uses the first optimization level.
    assert(options.includes('--O1'),'Use --no-peephole with --O1')
    assert(require('./peephole.cjs')(j.ops),'Target lacks code left by a disabled peephole pass')
    opts.push('-pragma','peephole off')
  }
  if(options.includes('--div-check')){
    opts.push('-pragma','divbyzerocheck on')
    const checked=j.ops.some(op=>/\b(?:_?divu?) /.test(op)) && j.ops.some(op=>op.includes('break 0x7'))
    // The pragma applies to the whole compilation unit. A caller without
    // division may need the exact profile of an earlier, recompiled helper.
    if(!checked){
      assert(linked==='unit'&&Buffer.isBuffer(source),'Target lacks integer divide check')
      const proven=expectedFor(j,linked,source).some(p=>{
        if(!p.context||p.profile!==opts.join(' '))return false
        for(let i=0;i+8<=p.ref.length;i+=4){
          const div=p.ref.readUInt32LE(i),trap=p.ref.readUInt32LE(i+4)
          if((div&0xfc00fffe)===0x1a&&trap===0x1cd)return true
        }
        return false
      })
      assert(proven,'Unit lacks verified context with this integer divide check profile')
    }
  }
  return opts
}
function checkC(src){
  const clean=src.toString().replace(/\\\r?\n/g,'').replace(/\/\*[\s\S]*?\*\//g,' ')
  assert(!/^[ \t]*#\s*(include|pragma|embed)|\b(__asm__?|asm|__emit|__I_\w+)\b/m.test(clean),'Expected ordinary C, no assembly or injected instructions')
}
function word(b,pos){
  return pos+4<=b.length?hex(b.readUInt32LE(pos)):'--------'
}
function expectedFor(j,linked,src){
  assert([true,false,'unit'].includes(linked),'Unknown build mode')
  assert(!j.unitOnly || linked==='unit','Use test-unit for separated code ranges')
  const tags=[...src.toString().matchAll(/\/\*\s*SH3_CONTEXT\s+0x([\da-fA-F]{8})\s*\*\//g)]
  if(linked!=='unit'){
    assert.equal(tags.length,0,'Use test-unit for an earlier function in the same compilation unit')
    assert.equal(j.lo,j.addr)
    return [{id:j.id,addr:j.addr,ref:j.ref}]
  }
  const target=j.sections?.length?j.sections:[{id:j.id,addr:j.addr,ref:j.ref}]
  const expected=[...target]
  let prior=0
  for(const tag of tags){
    // Only previously verified, complete predecessors in the same binary.
    // Compile them again, compare every byte and never credit them twice.
    const id=tag[1].toLowerCase()
    const p=j.image.functions.get(id)
    assert(p&&p.lo===p.addr&&p.bytes===p.span&&p.end<=j.lo&&p.addr>=prior,
      'Context must be a complete earlier function in address order in this image')
    const d=p.key.startsWith('main-')&&!exists(path.join(folder(p),'match.json'))?original(id):folder(p)
    assert(exists(path.join(d,'match.json')),'Unverified context '+id)
    const proof=JSON.parse(get(path.join(d,'match.json')))
    const ref=fromImage(p.image,p.addr,p.bytes)
    assert(proof.exact&&proof.differences===0&&proof.compiler===compiler&&
      (proof.key===p.key||proof.id===id)&&(proof.bytes??proof.compiledBytes)===p.bytes&&
      proof.text===sha(ref)&&proof.source===sha(fs.readFileSync(path.join(d,'candidate.c'))),
      'Invalid context receipt '+id)
    const profile=Array.isArray(proof.flags)?proof.flags.join(' '):proof.flags
    expected.push({id,addr:p.addr,ref,context:true,profile,hardware:proof.hardware})
    prior=p.end
  }
  assert(expected.length>1,'No separate functions identified in this target')
  return expected
}
function build(j,owner,source,linked,options=[],diffPath){
  const flags=flagsFor(j,options,linked,source)
  const expected=expectedFor(j,linked,source)
  checkC(source)
  const hw=hardware.prepare(j,options,'mwcc',linked,source,expected)
  assert.equal(sha(fs.readFileSync(exe)),compiler)
  const dir=fs.mkdtempSync(path.join(tmp,'extra-'))
  try {
    fs.writeFileSync(path.join(dir,'candidate.c'),hw.input)
    const p=spawnSync(exe,[...flags,'candidate.c'],{cwd:dir,encoding:'utf8',timeout:30000,windowsHide:true,env:{...process.env,MWCIncludes:dir}})
    if(p.error) throw p.error
    assert.equal(p.status,0,p.stdout+p.stderr)
    const object=fs.readFileSync(path.join(dir,'candidate.o'))
    let code,linkage,rodata,parts,tables=[]
    if(linked==='unit'||linked && (source.toString().match(/\/\*\s*SH3_RODATA\s/g)||[]).length>1)
      ({parts,linkage,tables}=linkUnit(dir,object,j,expected,source))
    else if(linked)({code,linkage,rodata}=link(dir,object,j.id,j.image,undefined,undefined,hw.proof?source:undefined))
    else{
      const plain=parse(object,1)
      assert(!plain.helper && !plain.rel.length && !plain.ro,'Use test-linked for unresolved references or read-only data')
      code=plain.bytes
    }
    if(linkage?.helper){
      const h=linkage.helper
      const other=j.image.functions.get(h.id)||main.functions.get(h.id)
      assert(other && other.addr===other.lo && other.bytes===other.span && other.bytes===h.bytes)
      assert.equal(h.sha256,sha(fromImage(other.image,other.addr,h.bytes)),'Incorrect helper')
    }
    const lines=['address   expected  actual    target instruction']
    let differences=0,spanBytes=0
    if(!parts)parts=[{code}]
    assert.equal(parts.length,expected.length)
    for(const [k,p] of expected.entries()){
      const actual=parts[k].code
      if(!p.context)spanBytes+=p.ref.length
      if(parts.length>1)lines.push('FUN_'+p.id+(p.context?' (verified context)':''))
      for(let i=0;i<Math.max(actual.length,p.ref.length);i+=4){
        const a=word(p.ref,i),b=word(actual,i)
        if(a!==b)differences++
        lines.push(hex(p.addr+i)+'  '+a+'  '+b+(a===b?'   ':' * ')+(!p.context&&i<p.ref.length?j.ops[(p.addr-j.lo+i)/4]:''))
      }
    }
    let tableMatches=true
    if(rodata)tables=[{...linkage.rodata,data:rodata}]
    for(const {address:a,data:rodata} of tables){
      const table=fromImage(j.image,a,rodata.length)
      assert(expected.every(p=>a+rodata.length<=p.addr || a>=p.addr+p.ref.length),'Table overlaps code')
      if(!rodata.equals(table)){
        tableMatches=false
        differences++
        lines.push(hex(a)+' * .rodata mismatch (verified separately)')
        for(let i=0;i<table.length;i+=4)if(word(table,i)!==word(rodata,i))
          lines.push(hex(a+i)+'  '+word(table,i)+'  '+word(rodata,i)+' * .rodata')
      }
    }
    if(diffPath)fs.writeFileSync(diffPath,lines.join('\n')+'\n')
    const exact=parts.every(({code},k)=>code.equals(expected[k].ref))&&tableMatches
    code=Buffer.concat(parts.filter((_,k)=>!expected[k].context).map(p=>p.code))
    return {owner,key:j.key,bodyBytes:j.bytes,spanBytes,compiledBytes:code.length,
      source:sha(source),text:sha(code),compiler,flags,options,linked,linkage:linkage||null,
      ...(hw.proof?{hardware:hw.proof}:{}),
      differences,exact}
  } finally {
    for(const f of ['candidate.c','candidate.o','candidate.elf','layout.ld','labelled.o'])
      fs.rmSync(path.join(dir,f),{force:true})
    if(!fs.readdirSync(dir).length)fs.rmdirSync(dir)
  }
}
function verify(j,receipt,src){
  assert(bridgeFree(j),'Main queue already owns '+j.key)
  assert(receipt.key===j.key && receipt.exact===true && receipt.differences===0)
  assert.equal(receipt.bodyBytes,j.bytes)
  const expected=expectedFor(j,receipt.linked,src)
  hardware.verify(j,receipt,'mwcc',src,expected)
  const ref=Buffer.concat(expected.filter(p=>!p.context).map(p=>p.ref))
  assert.equal(receipt.spanBytes,ref.length)
  assert.equal(receipt.compiledBytes,ref.length)
  if(receipt.linked==='unit'||receipt.linkage?.rodataSections){
    assert.deepEqual(receipt.linkage.sections,expected.map(p=>({id:p.id,address:p.addr,bytes:p.ref.length,sha256:sha(p.ref)})))
  }
  assert.equal(receipt.compiler,compiler)
  assert.deepEqual(receipt.flags,flagsFor(j,receipt.options,receipt.linked,src))
  assert.equal(receipt.source,sha(src))
  assert.equal(receipt.text,sha(ref))
  if(receipt.linked)assert.equal(receipt.linkage.linker,linkerSHA256)
  const tables=receipt.linkage?.rodataSections || (receipt.linkage?.rodata?[receipt.linkage.rodata]:[])
  if(receipt.linkage?.rodataSections)assert(tables.length>=2&&!receipt.linkage.rodata)
  if(tables.length){
    const tagged=[...src.toString().matchAll(/\/\*\s*SH3_RODATA\s+(0x[\da-fA-F]{8})\s*\*\//g)]
    assert.deepEqual(tables.map(t=>t.address),tagged.map(m=>Number(m[1])))
  }
  for(const ro of tables)assert.equal(sha(fromImage(j.image,ro.address,ro.bytes)),ro.sha256)
  const h=receipt.linkage?.helper
  if(h){
    const other=j.image.functions.get(h.id)||main.functions.get(h.id)
    assert(other && other.bytes===h.bytes && other.span===h.bytes)
    assert.equal(sha(fromImage(other.image,other.addr,h.bytes)),h.sha256)
  }
  const assigned=require('../routing.cjs').assignedTier(receipt.owner,j.tier,j.key)
  assert(receipt.owner.toLowerCase().split(/[-_]/)[0]===assigned.name.toLowerCase())
}
// Add externally called, proven unit components to the supplemental linker
// symbol list only. The inventory of scoring targets and bytes stays fixed.
const partSymbols=require('./part-symbols.cjs').resolve(main,all,folder,verify)
for(const id of partSymbols.keys())main.known.add(id)
module.exports={main,stages,all,found,work,folder,original,bridgeFree,getTarget,flagsFor,build,verify,get,exists,partSymbols}

