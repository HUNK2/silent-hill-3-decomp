// Puts the complete game files together from freshly built functions and
// compares them with the originals.
//
// Every tracked function is first blanked out of a copy of the original file.
// The holes are then filled only with the words the compiler or assembler has
// just produced. Everything outside tracked functions (headers, data, padding,
// untracked code) comes from the original file and is counted in the report.
//
// usage: node sh3/full/build.cjs [processes]. Writes sh3/full/out and report.json.
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict'),os=require('node:os')
const {fork}=require('node:child_process')
const {catalog,sha,hex}=require('../extended/inventory.cjs')
const {original,getTarget,folder,build,verify}=require('../extended/compilers.cjs')
const assembly=require('../assembly/lib.cjs')
const tmp=path.join(__dirname,'../tmp')

// Where the exact source of one function is. C always comes before assembly.
function sourceOf(space,id){
  const keys=space==='main'?['main-'+id,'split-'+id]:[space+'-'+id]
  if(space==='main'&&fs.existsSync(path.join(original(id),'match.json')))return {kind:'C',key:'main-'+id,dir:original(id),primary:true}
  for(const key of keys){
    const dir=folder({key})
    if(fs.existsSync(path.join(dir,'match.json')))return {kind:'C',key,dir,primary:false}
  }
  for(const [kind,dir] of [['handwritten',assembly.src],['temporary',assembly.temporary]])for(const key of keys){
    const file=path.join(dir,key+'.s')
    if(fs.existsSync(file))return {kind,key,file}
  }
  return null
}
// Returns [address, word] pairs as produced now, never read from the original.
// text replaces the working copy of the source, and must still be the verified one.
function produce(s,scratch,text){
  if(s.file)return assembly.build(s.key,text===undefined?fs.readFileSync(s.file,'utf8'):text.toString('utf8')).words
  const j=getTarget(s.key),m=JSON.parse(fs.readFileSync(path.join(s.dir,'match.json'))),src=text??fs.readFileSync(path.join(s.dir,'candidate.c'))
  assert.equal(sha(src),m.source,'Source changed since its match: '+s.key)
  const options=s.primary?[]:m.options
  if(s.primary){
    const level=m.flags.match(/-O([012]),p/)
    if(level)options.push('--O'+level[1])
    if(m.flags.includes('divbyzerocheck'))options.push('--div-check')
  }else verify(j,m,src)
  const fresh=build(j,m.owner||'full-build',src,s.primary?!!m.linkage:m.linked,options,scratch)
  assert(fresh.exact,'Not exact when rebuilt: '+s.key)
  assert.equal(fresh.text,m.text)
  // The third column is the compiler's own word at that address.
  const words=[]
  for(const line of fs.readFileSync(scratch,'utf8').split('\n')){
    const r=/^([0-9a-f]{8})  (?:[0-9a-f]{8}|-{8})  ([0-9a-f]{8}) /.exec(line)
    if(r)words.push([Number.parseInt(r[1],16),Number.parseInt(r[2],16)])
  }
  fs.rmSync(scratch)
  return words
}
function images(){
  const {main,found,stages}=catalog()
  assert.equal(found.raw,main.raw)
  return [main,found,...stages.values()]
}
function work(){
  process.on('message',jobs=>{
    const scratch=path.join(tmp,'full-'+process.pid+'.txt')
    for(const {space,id} of jobs){
      let r;try{r={space,id,words:produce(sourceOf(space,id),scratch)}}catch(e){r={space,id,error:e.message.slice(0,400)}}
      process.send(r)
    }
    process.send({done:true},()=>process.exit(0))
  })
}
async function run(count){
  const all=images(),jobs=[],files=new Map(),kinds={C:0,handwritten:0,temporary:0},failed=[]
  for(const im of all){
    const name=im.space==='main'||im.space==='found'?'SLUS_206.22':'overlay/'+im.space+'.bin'
    // 0 = from the original, 1 = blanked, 2 = filled with rebuilt code.
    if(!files.has(name))files.set(name,{raw:im.raw,out:Buffer.from(im.raw),state:new Uint8Array(im.raw.length),image:im})
    const f=files.get(name);im.file=f
    for(const [id,fn] of im.functions){
      const s=sourceOf(im.space,id)
      if(!s){failed.push(im.space+'-'+id+' has no source');continue}
      kinds[s.kind]++;jobs.push({space:im.space,id})
      for(const [a,b] of fn.spans)for(let i=a;i<b;i++){
        const p=i-im.start+im.offset
        assert.equal(f.state[p],0,'Owned twice '+hex(i));f.state[p]=1;f.out[p]=0xcc
      }
    }
  }
  for(const f of files.values())assert(!f.state.includes(1)||!f.out.equals(f.raw),'Blanking had no effect')
  const bySpace=new Map(all.map(im=>[im.space,im]));let done=0
  await Promise.all(Array.from({length:count},(_,n)=>new Promise((yes,no)=>{
    const c=fork(__filename,['--worker']);let finished=false
    c.on('message',r=>{
      if(r.done){finished=true;return}
      if(++done%1000===0)console.log(done,'of',jobs.length)
      if(r.error){failed.push(r.space+'-'+r.id+' '+r.error);return}
      const im=bySpace.get(r.space),f=im.file,spans=im.functions.get(r.id).spans
      for(const [a,w] of r.words){
        // Context functions and alignment words belong to other entries.
        if(!spans.some(s=>a>=s[0]&&a<s[1]))continue
        const p=a-im.start+im.offset;f.out.writeUInt32LE(w,p);f.state.fill(2,p,p+4)
      }
    })
    c.on('error',no);c.on('exit',x=>finished&&x===0?yes():no(Error('Worker stopped early')))
    c.send(jobs.filter((_,i)=>i%count===n))
  })))
  const rows=[]
  for(const [name,f] of files){
    const owned=[f.state.findIndex(Boolean),f.state.findLastIndex(Boolean)+1]
    let rebuilt=0,holes=0,other=0,untracked=0
    f.state.forEach((x,i)=>{if(x===2)rebuilt++;else if(x===1)holes++;else other++})
    // Nonzero words between the first and the last tracked function.
    for(let i=owned[0];i+4<=owned[1];i+=4)if(!f.state[i]&&f.raw.readUInt32LE(i))untracked+=4
    const row={file:name,bytes:f.raw.length,rebuilt,original:other,holes,untrackedBetweenFunctions:untracked,sha256:sha(f.out),expected:sha(f.raw)}
    row.identical=!holes&&f.out.equals(f.raw)&&row.sha256===row.expected
    rows.push(row)
    const dest=path.join(__dirname,'out',name);fs.mkdirSync(path.dirname(dest),{recursive:true});fs.writeFileSync(dest,f.out)
  }
  const sum=k=>rows.reduce((n,r)=>n+r[k],0)
  const report={checked:new Date().toISOString(),functions:jobs.length,kinds,files:rows.length,identical:rows.filter(r=>r.identical).length,
    bytes:sum('bytes'),rebuilt:sum('rebuilt'),original:sum('original'),holes:sum('holes'),failed,rows}
  fs.writeFileSync(path.join(__dirname,'report.json'),JSON.stringify(report,null,1)+'\n')
  console.log({...report,rows:undefined});console.log(rows.filter(r=>!r.identical));console.log(rows[0])
  process.exitCode=failed.length||report.identical!==report.files?1:0
}
module.exports={sourceOf,produce,images}
if(require.main===module){if(process.argv[2]==='--worker')work();else run(Number(process.argv[2])||Math.max(1,os.cpus().length-4)).catch(e=>{console.error(e);process.exitCode=1})}
