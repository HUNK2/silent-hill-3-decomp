// Compiles merged source files and compares every function in them with the
// original game. This is the test for steps 4 and 5.
// usage: node sh3/organise/check.cjs [--tree DIR] [file or folder ...]
// A file must still hold every function that list.json gives it.
const fs=require('fs'),path=require('path'),os=require('os'),{fork}=require('child_process'),L=require('./lib.cjs')
const {plain}=require('../names/symbols.cjs')
const args=process.argv.slice(2);let tree=path.join(__dirname,'out');if(args[0]==='--tree'){tree=path.resolve(args[1]);args.splice(0,2)}
// The compiler orders some constants by where Windows puts its memory, so the
// same source can miss once in a while. A file that misses is compiled again,
// and the result says so. TRIES=1 turns that off.
const TRIES=+process.env.TRIES||5
// Environment room for single files, see lib.cjs.
const ROOM=JSON.parse(fs.readFileSync(path.join(__dirname,'environment.json')))
const PRAGMA=/^#pragma (optimization_level ([012]|reset)|divbyzerocheck (on|reset)|peephole (off|reset))$/
function clean(file,text){
  const e=[],m=L.mask(text)
  if(/\b(asm|__asm__?|__emit|__I_\w+|_Pragma)\b/.test(m))e.push('assembly is not allowed here')
  for(const l of text.split('\n')){if(/^\s*#\s*pragma/.test(l)&&!PRAGMA.test(l.trim()))e.push('pragma: '+l);const i=/^\s*#\s*include\s+(.*)/.exec(l);if(i&&!/^"[\w-]+(\/[\w-]+)*\.h"\s*$/.test(i[1]))e.push('include: '+l)}
  return e
}
function headersOf(text,seen=new Set()){for(const m of text.matchAll(/^\s*#\s*include\s+"([^"]+)"/gm))if(!seen.has(m[1])){seen.add(m[1]);const p=path.join(tree,'include',m[1]);if(fs.existsSync(p))headersOf(fs.readFileSync(p,'utf8'),seen)}return seen}
const check=rel=>checkText(rel,fs.readFileSync(path.join(tree,rel),'utf8').replace(/\r\n/g,'\n'))
// A published tree has them in functions.csv instead, with every other function.
let csv
function published(rel){
  if(!csv||csv.tree!==tree){csv={tree,files:new Map()};for(const l of fs.readFileSync(path.join(tree,'functions.csv'),'utf8').trim().split('\n').slice(1)){const [,,,address,,file]=l.split(',');if(!csv.files.has(file))csv.files.set(file,[]);csv.files.get(file).push(address.slice(2))}}
  const known=new Set(JSON.parse(fs.readFileSync(path.join(__dirname,'list.json')))[rel].functions);return (csv.files.get(rel)||[]).filter(id=>!known.has(id))
}
function added(rel){const d=path.join(tree,'added');if(!fs.existsSync(d)&&fs.existsSync(path.join(tree,'functions.csv')))return published(rel);return fs.existsSync(d)?fs.readdirSync(d).filter(f=>fs.readFileSync(path.join(d,f),'utf8').trim()===rel).map(f=>f.slice(0,8)):[]}
function checkText(rel,text,extra=[]){
  const list=JSON.parse(fs.readFileSync(path.join(__dirname,'list.json')))[rel];if(!list)return ['not in list.json']
  // Functions added to a tree by hand are listed in its added folder, one small file each.
  list.functions=[...new Set([...list.functions,...extra,...added(rel)])]
  const e=clean(rel,text)
  for(const h of headersOf(text)){const p=path.join(tree,'include',h);if(!fs.existsSync(p)){e.push('no header '+h);continue}
    if(h.startsWith('ps2-helpers/')){if(!fs.readFileSync(p).equals(fs.readFileSync(path.join(L.root,'sh3/extended/hardware',path.basename(h)))))e.push('changed helper '+h)}else e.push(...clean(h,fs.readFileSync(p,'utf8')).map(x=>h+' '+x))}
  if(e.length)return e
  const c=L.compile(text,path.join(tree,'include'),ROOM[rel]);if(c.errors)return ['does not compile: '+c.errors.replace(/### mwccps2.exe Usage Warning:[\s\S]*?not found\s*/,'').slice(0,1500)]
  const r=L.compare(c.object,text,list.program);if(r.tables)e.push('tables: '+r.tables)
  // A function that is still a single file may appear as a static copy, because
  // its callers contain it. It is never counted, so its own bytes do not matter.
  const mine=new Set(list.functions),flat=plain(L.mask(text))
  for(const [id,x] of r.functions)if(mine.has(id)){if(x)e.push('FUN_'+id+': '+x)}
    else if(!new RegExp('\\bstatic\\b[^;{}()]*\\bFUN_'+id+'\\s*\\(').test(flat)){if(x)e.push('FUN_'+id+': '+x)}
  for(const id of list.functions)if(!r.functions.has(id))e.push('FUN_'+id+' is missing')
  return e
}
module.exports={check,checkText,setTree:t=>{tree=path.resolve(t)}}
if(args[0]==='--worker'){process.on('message',f=>{if(f===null){L.done();process.exit(0)}let e,n=0;do{n++;try{e=check(f)}catch(x){e=[x.message.slice(0,500)]}}while(e.length&&n<TRIES&&!/^(does not compile|not in list|no header|pragma|assembly)/.test(e[0]));process.send([f,e,n])})}
else if(require.main===module){
  const list=JSON.parse(fs.readFileSync(path.join(__dirname,'list.json')));let F=Object.keys(list);if(args.length)F=F.filter(f=>args.some(a=>{a=a.replace(/\\/g,'/');return f===a||f.startsWith(a.replace(/\/$/,'')+'/')}))
  if(!F.length){console.log('No such file');process.exit(1)}
  const Q=F.slice().sort((a,b)=>list[b].functions.length-list[a].functions.length),n=Math.min(Q.length,args.length?4:Math.max(1,os.cpus().length-4));let live=n,bad=0,fns=0,again=[]
  for(let i=0;i<n;i++){const c=fork(__filename,['--tree',tree,'--worker']);c.send(Q.shift()??null);c.on('message',([f,e,t])=>{if(!e.length&&t>1)again.push(f+' ('+t+')');if(e.length){bad++;console.log(f+'\n  '+e.slice(0,12).join('\n  '))}else fns+=list[f].functions.length+added(f).length;c.send(Q.shift()??null)});c.on('exit',x=>{if(x)bad++;if(!--live){if(again.length)console.log('Exact after more than one try:',again.join(', '));console.log(F.length,'files,',fns,'functions exact,',bad,'files with problems');process.exitCode=bad?1:0}})}
}
