// Builds the game's code from src and compares it with the original.
//
// All source is read from src and nowhere else. Every tracked function is first
// blanked out of a copy of the original file, and the holes are filled only with
// what the compilers and the assembler have just produced. Everything else
// (headers, data, padding, untracked code) still comes from the original file,
// and the report counts it.
//
// usage: node sh3/build.cjs [--src DIR] [--out DIR] [--jobs N]
// Writes the game files and report.json to build/.
const fs=require('fs'),path=require('path'),os=require('os'),assert=require('assert/strict'),{fork}=require('child_process')
const {sha,hex}=require('./extended/inventory.cjs'),{sourceOf,produce,images}=require('./full/build.cjs')
const L=require('./organise/lib.cjs'),S=require('./names/symbols.cjs'),root=path.join(__dirname,'..'),TRIES=5
const arg=(n,d)=>{const i=process.argv.indexOf('--'+n);return i<0?d:process.argv[i+1]}
const src=path.resolve(arg('src',path.join(root,'src'))),out=path.resolve(arg('out',path.join(root,'build')))
const cells=l=>[...l.matchAll(/("(?:[^"]|"")*"|[^,]*)(?:,|$)/g)].map(m=>m[1].replace(/^"|"$/g,'').replace(/""/g,'"'))
const rows=()=>fs.readFileSync(path.join(src,'functions.csv'),'utf8').trim().split('\n').slice(1).map(l=>{const [name,,program,address,bytes,file,source]=cells(l);return {name,program,id:address.slice(2),bytes:+bytes,file,source}})
const nameOf=im=>im.space==='main'||im.space==='found'?'SLUS_206.22':'overlay/'+im.space+'.bin'

// A file with one function. Its names are turned back into addresses, and produce() accepts
// the result only if it is the verified text. A few files have no names in them.
function single(job,scratch,raw){
  const s=sourceOf(job.space,job.ids[0]),labels=Buffer.from(S.toLabels(raw.toString('utf8')))
  try{return produce(s,scratch,labels)}catch(e){if(labels.equals(raw)||/^Not exact when rebuilt/.test(e.message))throw e;return produce(s,scratch,raw)}
}
// One source file. Returns [address, bytes, is a table] pieces as just produced.
function make(job,room,scratch){
  const file=path.join(src,job.file)
  if(!job.merged){
    // The same unsteadiness as below: a miss is compiled again and reported.
    for(let tries=1;;tries++){
      let words;try{words=single(job,scratch,fs.readFileSync(file))}catch(e){if(tries===TRIES||!/^Not exact when rebuilt/.test(e.message))throw e;continue}
      return {pieces:words.map(([a,w])=>{const b=Buffer.alloc(4);b.writeUInt32LE(w);return [a,b.toString('hex'),false]}),tries}
    }
  }
  const text=fs.readFileSync(file,'utf8').replace(/\r\n/g,'\n')
  // The compiler orders some constants differently now and then (see
  // organise/README.md). A file that misses is compiled again and reported.
  for(let tries=1;;tries++){
    const c=L.compile(text,path.join(src,'include'),room[job.file]);if(c.errors)throw Error('does not compile: '+c.errors.slice(-600))
    const pieces=[],r=L.compare(c.object,text,job.program,(a,d,table)=>pieces.push([a,d.toString('hex'),table]))
    const wrong=job.ids.filter(id=>r.functions.get(id)!==null).map(id=>id+' '+(r.functions.get(id)||'is missing'));if(r.tables)wrong.push(r.tables)
    if(!wrong.length)return {pieces,tries}
    if(tries===TRIES)throw Error('not exact: '+wrong.slice(0,6).join(', '))
  }
}
function work(){
  const room=JSON.parse(fs.readFileSync(path.join(__dirname,'organise/environment.json'))),scratch=path.join(__dirname,'tmp','build-'+process.pid+'.txt')
  process.on('message',job=>{
    if(!job){L.done();process.exit(0)}
    let r;try{r=make(job,room,scratch)}catch(e){r={error:e.message.slice(0,700)}}
    process.send({n:job.n,...r})
  })
}
async function run(){
  const start=Date.now(),files=new Map(),jobs=new Map(),failed=[],again=[]
  // 0 = from the original, 1 = blanked, 2 = built code, 3 = built table.
  for(const im of images()){
    const n=nameOf(im);if(!files.has(n))files.set(n,{raw:im.raw,out:Buffer.from(im.raw),state:new Uint8Array(im.raw.length),owner:new Int32Array(im.raw.length).fill(-1),images:[]})
    files.get(n).images.push(im)
  }
  const list=rows(),seen=new Set(),kinds={}
  for(const r of list){
    const f=files.get(r.program),im=f?.images.find(i=>i.functions.has(r.id));assert(im,'Unknown function in functions.csv: '+r.id)
    assert(!seen.has(r.program+r.id),'Listed twice: '+r.id);seen.add(r.program+r.id);kinds[r.source]=(kinds[r.source]||0)+1
    const merged=!/(^|\/)[0-9a-f]{8}\.[cs]$/.test(r.file)
    if(!jobs.has(r.file))jobs.set(r.file,{n:jobs.size,file:r.file,program:r.program,space:im.space,merged,ids:[],bytes:0})
    const j=jobs.get(r.file);assert.equal(j.program,r.program);j.ids.push(r.id);j.bytes+=r.bytes
    for(const [a,b] of im.functions.get(r.id).spans)for(let i=a;i<b;i++){
      const p=i-im.start+im.offset;assert.equal(f.state[p],0,'Owned twice '+hex(i));f.state[p]=1;f.owner[p]=j.n;f.out[p]=0xcc
    }
  }
  for(const [n,f] of files)for(const im of f.images)for(const id of im.functions.keys())if(!seen.has(n+id))failed.push(n+' '+id+': not in functions.csv')
  const all=[...jobs.values()],queue=all.slice().sort((a,b)=>b.merged-a.merged||b.bytes-a.bytes),count=+arg('jobs',Math.max(1,os.cpus().length-4))
  console.log(list.length,'functions in',all.length,'source files,',count,'at a time')
  let finished=0
  await Promise.all(Array.from({length:Math.min(count,queue.length)},()=>new Promise((yes,no)=>{
    const c=fork(__filename,['--worker','--src',src]);c.send(queue.shift()??null)
    c.on('message',r=>{
      const j=all[r.n],f=files.get(j.program),im=f.images[0]
      if(++finished%500===0)console.log(finished,'of',all.length,'files')
      if(r.error)failed.push(j.file+': '+r.error)
      else{
        if(r.tries>1)again.push(j.file+' ('+r.tries+')')
        for(const [a,h,table] of r.pieces){const d=Buffer.from(h,'hex');for(let i=0;i<d.length;i++){
          const p=a+i-im.start+im.offset
          // A table lies in data that no function owns. Code goes only where this file's own functions are.
          if(table?f.owner[p]===-1:f.owner[p]===j.n){f.out[p]=d[i];f.state[p]=table?3:2}
        }}
      }
      c.send(queue.shift()??null)
    })
    c.on('error',no);c.on('exit',x=>x===0?yes():no(Error('Worker stopped early')))
  })))
  const report=[]
  for(const [name,f] of files){
    const n=[0,0,0,0];for(const x of f.state)n[x]++
    report.push({file:name,bytes:f.raw.length,code:n[2],tables:n[3],original:n[0],holes:n[1],sha256:sha(f.out),expected:sha(f.raw),identical:!n[1]&&f.out.equals(f.raw)})
    const to=path.join(out,name);fs.mkdirSync(path.dirname(to),{recursive:true});fs.writeFileSync(to,f.out)
  }
  const sum=k=>report.reduce((n,r)=>n+r[k],0),identical=report.filter(r=>r.identical).length
  const total={built:new Date().toISOString(),seconds:Math.round((Date.now()-start)/1000),source:path.relative(root,src).replaceAll('\\','/'),functions:list.length,kinds,sourceFiles:all.length,gameFiles:report.length,identical,
    bytes:sum('bytes'),code:sum('code'),tables:sum('tables'),original:sum('original'),holes:sum('holes'),compiledAgain:again,failed}
  fs.writeFileSync(path.join(out,'report.json'),JSON.stringify({...total,rows:report},null,1)+'\n')
  console.log(total);for(const r of report)if(!r.identical)console.log('Differs:',r.file,r.holes,'bytes not built')
  console.log(identical===report.length&&!failed.length?'OK: all '+identical+' game files are identical to the original':'NOT identical')
  process.exitCode=failed.length||identical!==report.length?1:0
}
if(process.argv.includes('--worker'))work();else run().catch(e=>{console.error(e);process.exitCode=1})
