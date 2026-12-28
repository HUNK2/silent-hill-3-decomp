// Sends every merged source file through the mod builder's linker, unedited.
// Nothing may come out changed, or need spare memory.
// usage: node sh3/mod-check.cjs [PART OF]   e.g. 1 6 for the first of six parts
const fs=require('fs'),path=require('path'),L=require('./organise/lib.cjs'),{link,programOf}=require('./mod.cjs')
const src=path.join(__dirname,'../src'),[part,of]=process.argv.slice(2).map(Number),room=JSON.parse(fs.readFileSync(path.join(__dirname,'organise/environment.json')))
const walk=d=>fs.readdirSync(d,{withFileTypes:true}).flatMap(e=>e.isDirectory()?walk(path.join(d,e.name)):[path.join(d,e.name)])
const files=['game','stages'].flatMap(d=>walk(path.join(src,d))).map(f=>path.relative(src,f).replaceAll('\\','/')).filter(f=>f.endsWith('.c')&&!f.includes('/separate/')&&!/\/[0-9a-f]{8}\.c$/.test(f)).filter((f,i)=>!of||i%of===part-1)
let bad=0
for(const file of files){
  const text=fs.readFileSync(path.join(src,file),'utf8').replace(/\r\n/g,'\n');let last
  for(let t=0;t<5;t++){
    try{const c=L.compile(text,path.join(src,'include'),room[file]);if(c.errors)throw Error('does not compile')
      const r=link([{file,program:programOf(file),text,object:c.object}]);last=r.changed.length||r.used?r.used+' bytes moved, changed: '+r.changed.map(c=>c.name).slice(0,5).join(', '):''
    }catch(e){last=e.message.split('\n')[0]}
    if(!last)break
  }
  if(last){bad++;console.log(file+': '+last)}
}
L.done();console.log(files.length+' files, '+bad+' with a difference');process.exitCode=bad?1:0
