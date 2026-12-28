// Alternate compiler for library code. Use the same original image, target
// ranges, ELF parser and LLD relocation checks as the supplemental queue.
const fs=require('node:fs')
const path=require('node:path')
const assert=require('node:assert/strict')
const {spawnSync}=require('node:child_process')
const {sha,hex,fromImage}=require('./inventory.cjs')
const {parse,link,linkerSHA256}=require('./mips-link.cjs')
const linux=require('./ee-linux.cjs')
const hardware=require('./hardware.cjs')
const {helpers}=require('./libgcc.cjs')
const context=require('./ee-context.cjs')
// --as-linux keeps the GCC 2.9 compiler and uses the assembler of the 2.96 profile,
// which fills delay slots. Every other --ee-gcc build uses the original assembler.
const selected=options=>options.includes('--ee-296')?linux:
  options.includes('--as-linux')?{compiler,assembler:linux.assembler,runtime:linux.runtime,text:true}:{compiler,assembler}
const isGcc=x=>x==='--ee-gcc'||x==='--ee-296'
const root=path.resolve(__dirname,'../tools/ee-gcc')
const compiler='124f7c6870b7facbaecbc51f0b87c0aad46db5f6ed491c21638e1da991e45be5'
const assembler='5ae3c981bb4e105bd1edfc48c11f15a932dbbf4680be46edc46c55a869885f9e'
function assemblerFlags(options){
  return ['-G0','-EL',...(options.includes('--as-debug')?['-g','-gstabs']:[])]
}
const cc=path.join(root,'cc1-2.9.exe'),as=path.join(root,'ee-as.exe')
function flagsFor(j,options,linked,source){
  assert(Array.isArray(options)&&options.filter(isGcc).length===1)
  options=hardware.selection(j,options,options.includes('--ee-296')?'ee-296':'ee-gcc').normal
  if(j.unitOnly)assert(options.includes('--ee-296')&&j.sections?.length>1,'Multipart GNU units require EE 2.96')
  else assert(j.lo===j.addr&&j.ref.length===j.span,'EE GCC requires a complete contiguous span')
  assert.equal(new Set(options).size,options.length,'Duplicate compiler option')
  assert(!options.includes('--as-debug')||options.includes('--ee-296'),'Debug assembler profile requires EE 2.96')
  assert(!options.includes('--as-linux')||options.includes('--ee-gcc'),'The Linux assembler option requires EE GCC 2.9')
  const opts=options.filter(x=>!isGcc(x)&&x!=='--as-debug'&&x!=='--as-linux')
  assert(opts.length<=1&&opts.every(x=>/^--O[0123]$/.test(x)),'Specify at most one optimization level')
  return ['-quiet',opts.length?opts[0].slice(1):'-O2','-G0',...(j.unitOnly||context.uses(linked,source)?['-ffunction-sections']:[])]
}
function checkC(source){
  const text=source.toString('utf8')
  assert(text.trim()&&!source.includes(0))
  // cc1 takes self-contained C, without a preprocessor or user assembly.
  assert(!/^[ \t]*#|\\\r?\n|\b(?:__asm__?|asm|__emit|__I_\w+|_Pragma|__attribute__?)\b/m.test(text),
    'EE GCC expects standalone C without directives, attributes or assembly')
}
function invoke(exe,hash,args,dir){
  assert.equal(sha(fs.readFileSync(exe)),hash,'Unexpected PS2 tool digest')
  const result=spawnSync(exe,args,{cwd:dir,windowsHide:true,encoding:'utf8',timeout:30000,
    env:{SystemRoot:process.env.SystemRoot,WINDIR:process.env.WINDIR,TEMP:dir,TMP:dir}})
  if(result.error)throw result.error
  assert.equal(result.status,0,result.stdout+result.stderr)
}
function forLLD(object,adjacentIds){
  // This assembler omits the two local compiler labels when counting local
  // symbols for sh_info. The Linux assembler also emits an empty RELA
  // section next to REL, which LLD rejects. Correct only ELF header metadata.
  // Symbol order, all relocation records and the entire code stay intact.
  const p=parse(object,1,adjacentIds)
  const n=p.symbols.findIndex(s=>!s.local)
  assert(n>0&&p.symbols.slice(n).every(s=>!s.local))
  const fixed=Buffer.from(object)
  const table=object.readUInt32LE(32)
  if(n!==p.table.info){
    const labels=p.symbols.slice(p.table.info,n)
    assert.deepEqual(labels.map(s=>s.name),['gcc2_compiled.','__gnu_compiled_c'])
    assert(labels.every(s=>s.local&&s.section===p.text.n&&!s.kind&&!s.size&&!s.value))
    fixed.writeUInt32LE(n,table+p.table.n*40+28)
  }
  for(const s of p.sections){
    if(!['.rela.text','.rela.rodata'].includes(s.name)||s.type!==4||s.size!==0)continue
    const section=s.name==='.rela.text'?p.text:p.ro
    assert(section&&s.info===section.n&&s.link===p.table.n)
    assert(p.sections.some(t=>t.type===9&&t.info===section.n&&t.link===p.table.n&&t.size>0))
    fixed.writeUInt32LE(0,table+s.n*40+4)
  }
  const next=parse(fixed,1,adjacentIds)
  assert.deepEqual(next.bytes,p.bytes)
  assert.deepEqual(next.symbols,p.symbols)
  assert.deepEqual(next.rel,p.rel)
  for(const r of p.sections.filter(s=>s.size&&[4,9].includes(s.type)))
    assert.deepEqual(fixed.subarray(r.offset,r.offset+r.size),object.subarray(r.offset,r.offset+r.size))
  return fixed
}
const word=(code,i)=>i>=code.length?'--------':hex(code.readUInt32LE(i))
function build(j,owner,source,linked,options,diffPath){
  const flags=flagsFor(j,options,linked,source)
  const asFlags=assemblerFlags(options)
  // Optional pairs are compiled as a single span, without -ffunction-sections.
  // A required, noncontiguous unit keeps its independent section workflow.
  const withContext=context.uses(linked,source)?context.expected(j,source,options):null
  const adjacent=linked==='unit'&&!j.unitOnly&&!withContext?require('./ee-adjacent.cjs').expected(j):null
  const adjacentIds=adjacent?.map(p=>p.id)
  assert(j.unitOnly?linked==='unit':typeof linked==='boolean'||adjacent||withContext,'Use test-unit only for multipart EE targets')
  if(adjacent)assert(!source.includes('SH3_CONTEXT'),'Only the two inventoried routines are allowed')
  checkC(source)
  const hw=hardware.prepare(j,options,options.includes('--ee-296')?'ee-296':'ee-gcc',linked,source)
  const dir=fs.mkdtempSync(path.resolve(__dirname,'../tmp/ee-gcc-'))
  try{
    fs.writeFileSync(path.join(dir,'candidate.c'),hw.input)
    const tool=selected(options)
    const objPath=path.join(dir,'candidate.o')
    if(tool===linux)fs.writeFileSync(objPath,linux.assemble(hw.input,flags[1],asFlags.includes('-g'),flags.includes('-ffunction-sections')))
    else {
      invoke(cc,compiler,[...flags,'candidate.c','-o','candidate.s'],dir)
      if(tool.text)fs.writeFileSync(objPath,linux.assembleText(fs.readFileSync(path.join(dir,'candidate.s'))))
      else invoke(as,assembler,[...asFlags,'-o','candidate.o','candidate.s'],dir)
    }
    const object=fs.readFileSync(objPath)
    if(j.unitOnly||withContext){
      const result=require('./ee-units.cjs').compare(dir,object,j,source,diffPath,withContext)
      return {owner,key:j.key,bodyBytes:j.bytes,source:sha(source),compiler:tool.compiler,assembler:tool.assembler,
        runtime:tool.runtime,flags,asFlags,options,linked,...result}
    }
    const input=parse(object,1,adjacentIds)
    assert(!input.helper,'One complete C function required')
    assert(!input.sections.some(s=>s.size&&['.data','.bss','.sdata','.sbss','.rdata'].includes(s.name)),
      'Use named external data for library symbols')
    const tags=[...source.toString().matchAll(/\/\*\s*SH3_RODATA\s+(0x[\da-fA-F]{8})\s*\*\//g)]
    assert.equal(tags.length,input.ro?1:0,'Provide exactly one tag for the compiler-generated table')
    let code=input.bytes,linkage=null,rodata
    if(linked){
      const prepared=forLLD(object,adjacentIds)
      fs.writeFileSync(objPath,prepared)
      ;({code,linkage,rodata}=link(dir,prepared,j.id,j.image,'libgcc',adjacentIds))
    }else assert(!input.rel.length&&!input.ro,'External references require test-linked')
    const ref=fromImage(j.image,j.lo,j.span)
    assert.deepEqual(ref,j.ref)
    const diff=['address   expected  actual    target instruction']
    let differences=0
    for(let i=0;i<Math.max(code.length,ref.length);i+=4){
      const a=word(ref,i),b=word(code,i)
      if(a!==b)differences++
      diff.push(hex(j.lo+i)+'  '+a+'  '+b+(a===b?'   ':' * ')+(j.ops[i/4]||''))
    }
    const layoutMatches=!adjacent||require('node:util').isDeepStrictEqual(linkage.adjacent,adjacent)
    if(!layoutMatches){
      for(const [i,p] of adjacent.entries()){
        const actual=linkage.adjacent[i]
        if(p.address!==actual.address||p.bytes!==actual.bytes){
          diff.push('FUN_'+p.id+' * expected '+hex(p.address)+'+'+p.bytes+', got '+hex(actual.address)+'+'+actual.bytes)
        }
      }
      if(!differences)differences++
    }
    let tableMatches=true
    if(input.ro){
      const address=Number(tags[0][1])
      assert(rodata&&rodata.length===input.ro.size&&address===linkage.rodata.address)
      assert(address>=j.lo+j.span||address+rodata.length<=j.lo,'Read-only data overlaps code')
      const expected=fromImage(j.image,address,rodata.length)
      tableMatches=rodata.equals(expected)
      if(!tableMatches){
        differences++
        diff.push(hex(address)+' * .rodata mismatch')
      }
    }
    if(diffPath)fs.writeFileSync(diffPath,diff.join('\n')+'\n')
    return {owner,key:j.key,bodyBytes:j.bytes,spanBytes:ref.length,compiledBytes:code.length,
      source:sha(source),text:sha(code),compiler:tool.compiler,assembler:tool.assembler,flags,asFlags,options,linked,linkage,
      ...(tool.runtime?{runtime:tool.runtime}:{}),
      ...(hw.proof?{hardware:hw.proof}:{}),
      differences,exact:code.equals(ref)&&tableMatches&&layoutMatches}
  }finally{
    for(const name of ['candidate.c','candidate.s','candidate.o','candidate.elf','layout.ld','labelled.o'])
      fs.rmSync(path.join(dir,name),{force:true})
    if(!fs.readdirSync(dir).length)fs.rmdirSync(dir)
  }
}
function verify(j,r,src){
  if(j.key.startsWith('main-'))assert(require('./build.cjs').bridgeFree(j),'Original queue already has this target')
  checkC(src)
  hardware.verify(j,r,r.options.includes('--ee-296')?'ee-296':'ee-gcc',src)
  assert(r.exact===true&&r.differences===0&&r.key===j.key)
  const assigned=require('../routing.cjs').assignedTier(r.owner,j.tier,j.key)
  assert.equal(r.owner.split(/[-_]/)[0],assigned.name.toLowerCase())
  const tool=selected(r.options)
  assert.equal(r.compiler,tool.compiler)
  assert.equal(r.assembler,tool.assembler)
  assert.equal(r.runtime,tool.runtime)
  assert.deepEqual(r.asFlags,assemblerFlags(r.options))
  assert.deepEqual(r.flags,flagsFor(j,r.options,r.linked,src))
  assert.equal(r.bodyBytes,j.bytes)
  if(j.unitOnly||context.uses(r.linked,src)){
    assert.equal(r.source,sha(src))
    return require('./ee-units.cjs').verify(j,r,j.unitOnly?null:context.expected(j,src,r.options))
  }
  assert.equal(r.compiledBytes,j.span)
  assert.equal(r.spanBytes,j.span)
  assert.equal(r.source,sha(src))
  assert.equal(r.text,sha(fromImage(j.image,j.lo,j.span)))
  if(r.linked==='unit'){
    assert(!src.includes('SH3_CONTEXT'))
    assert.deepEqual(r.linkage?.adjacent,require('./ee-adjacent.cjs').expected(j))
  }else{
    assert.equal(typeof r.linked,'boolean')
    assert(!r.linkage?.adjacent,'Adjacent GNU receipts require test-unit')
  }
  if(r.linked){
    assert.equal(r.linkage?.linker,linkerSHA256)
    assert(r.linkage.relocations>0&&!r.linkage.helper&&!r.linkage.rodataSections)
    require('./kernel-link.cjs').verify(j,r.linkage)
    for(const [name,address] of Object.entries(r.linkage.bindings)){
      if(name.startsWith('KERNEL_'))continue // Already checked against the loader and original J/JAL.
      if(/^(FUN|D)_[0-9a-fA-F]{8}$/.test(name)){
        assert.equal(address,'0x'+name.split('_')[1].toLowerCase())
      }else{
        assert(Object.hasOwn(helpers,name)&&j.image.known.has(helpers[name]))
        assert.equal(address,'0x'+helpers[name])
      }
    }
  }else assert.equal(r.linkage,null)
  const tags=[...src.toString().matchAll(/\/\*\s*SH3_RODATA\s+(0x[\da-fA-F]{8})\s*\*\//g)]
  const ro=r.linkage?.rodata
  assert.equal(tags.length,ro?1:0)
  if(ro){
    assert.equal(ro.address,Number(tags[0][1]))
    assert(ro.bytes>0&&(ro.address>=j.lo+j.span||ro.address+ro.bytes<=j.lo))
    assert.equal(sha(fromImage(j.image,ro.address,ro.bytes)),ro.sha256)
  }
}
module.exports={flagsFor,build,verify,compiler,assembler,forLLD,isGcc}
