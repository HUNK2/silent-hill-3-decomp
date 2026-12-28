// Builds a changed game. The exact build (build.cjs) is a separate program and
// is not affected: src is only read, and the result goes to build/mods/NAME.
//
// A mod is a folder, mods/NAME, that holds only what differs from src, at the
// same place: mods/NAME/game/menu/message_text.c replaces that file. New C files
// may have any other name. Files that the mod does not contain are the original.
//
// - An edited function that still fits stays at its address.
// - A longer one goes to spare memory, and a jump at the old address leads there.
// - New functions, constants and variables go to spare memory too.
//
// Spare memory: 0x01f7ae00 to 0x01fa0000, between the stage area and the heap.
// The game's own debug report calls it the free segment. It is cleared at start,
// so a build that uses it makes the start-up loop stop before it.
//
// usage: node sh3/mod.cjs NAME [--disc]
// --disc also writes build/disc/game.iso (see disc.cjs).
const fs=require('fs'),path=require('path'),assert=require('assert/strict')
const {hex,sha}=require('./extended/inventory.cjs'),L=require('./organise/lib.cjs'),{nameOf,label}=require('./names/symbols.cjs')
const root=path.join(__dirname,'..'),src=path.join(root,'src'),PROGRAM='SLUS_206.22'
const SPARE=0x01f7ae00,END=0x01fa0000,FIRST=SPARE+16,TRIES=5
const align=(x,n)=>Math.ceil(x/n)*n
const slash=p=>p.replaceAll('\\','/')
const walk=d=>fs.readdirSync(d,{withFileTypes:true}).flatMap(e=>e.isDirectory()?walk(path.join(d,e.name)):[path.join(d,e.name)])
const title=(id,program)=>{const n=nameOf('FUN_'+id,program===PROGRAM?undefined:program.slice(8,-4));return n||'FUN_'+id}
const programOf=file=>{const m=/^stages\/(?:separate\/)?(\w+?)(?:\/|\.c$|_[0-9a-f]{8}\.c$)/.exec(file);return m&&fs.existsSync(path.join(root,'build/overlay',m[1]+'.bin'))?'overlay/'+m[1]+'.bin':PROGRAM}

function parse(b){
  const u=i=>b.readUInt32LE(i),h=i=>b.readUInt16LE(i),S=Array.from({length:h(48)},(_,n)=>{const p=u(32)+40*n;return {n,name:u(p),type:u(p+4),flags:u(p+8),size:u(p+20),off:u(p+16),link:u(p+24),info:u(p+28),align:u(p+32)||1,rel:[]}})
  const str=(s,i)=>b.toString('latin1',s.off+i,b.indexOf(0,s.off+i));const names=S[h(50)];for(const s of S)s.name=str(names,s.name)
  const t=S.find(s=>s.type===2),sym=Array.from({length:t.size/16},(_,i)=>{const p=t.off+16*i;return {name:str(S[t.link],u(p)),at:u(p+4),size:u(p+8),type:b[p+12]&15,global:b[p+12]>>>4,n:h(p+14)}})
  for(const s of S){s.data=s.type===8?Buffer.alloc(s.size):Buffer.from(b.subarray(s.off,s.off+s.size))
    if(s.type===9)for(let k=0;k<s.size;k+=8){const x=s.data.readUInt32LE(k+4);S[s.info].rel.push({at:s.data.readUInt32LE(k),kind:x&255,s:sym[x>>>8]})}
    assert(s.type!==4||!s.size,'Unexpected relocation form')}
  // Memory sections: code, constants, variables. .mwcats is compiler bookkeeping.
  const used=S.filter(s=>(s.flags&2)&&s.size&&s.name!=='.mwcats'&&s.name!=='.reginfo')
  for(const s of used){s.code=!!(s.flags&4);if(s.code){const f=sym.filter(x=>x.type===2&&x.n===s.n);assert.equal(f.length,1);s.fn=f[0].name;s.id=/^FUN_([0-9a-f]{8})$/.exec(s.fn)?.[1]}}
  return {used,sym}
}
// The room a function has at its own address. Some tracked entries consist of
// several functions, so any entry that covers the address counts.
const covers=new Map()
function roomOf(program,id){
  const a=parseInt(id,16)
  if(!covers.has(program)){const im=L.image(program),cat=require('./extended/build.cjs'),l=[];for(const m of im===cat.main?[cat.main,cat.found]:[im])for(const f of m.functions.values())for(const x of f.spans)l.push([...x,f]);covers.set(program,l.sort((x,y)=>x[0]-y[0]))}
  // Ranges of the same entry belong together when nothing else lies between them.
  const l=covers.get(program);let i=l.findIndex(([x,y])=>a>=x&&a<y);if(i<0)return 0
  while(l[i+1]?.[2]===l[i][2])i++
  return l[i][1]-a
}
const original=(program,at,n)=>{const im=L.image(program),i=at-im.start+im.offset;return at>=im.start&&at+n<=im.dataEnd?im.raw.subarray(i,i+n):Buffer.alloc(0)}

// Links the objects of all changed files. units: {file, program, text, object}
// guess: a trial with one file, where names from other files may be unknown.
function link(units,guess){
  const globals=new Map();let next=FIRST
  const spare=s=>{next=align(next,Math.max(16,s.align));s.at=next;s.moved=true;next+=s.size;assert(next<=END,'The mod needs more than the '+(END-FIRST)+' bytes of spare memory')}
  for(const u of units){
    Object.assign(u,parse(u.object))
    u.tags=[...u.text.matchAll(/\/\*\s*SH3_RODATA\s+(0x[\da-fA-F]{8})\s*\*\//g)].map(m=>Number(m[1]))
    const homes=u.used.filter(s=>s.id).map(s=>parseInt(s.id,16)).sort((a,b)=>a-b)
    for(const s of u.used){
      // Two functions can share one entry, so the next one ends the room as well.
      if(s.id){s.home=parseInt(s.id,16);const after=homes.find(a=>a>s.home)??Infinity;s.room=Math.min(roomOf(u.program,s.id),after-s.home);assert(s.room,'Not a function of '+u.program+': '+s.fn)
        if(s.size<=s.room)s.at=s.home;else{assert(s.room>=8,'No room for a jump: '+title(s.id,u.program));spare(s)}}
      else if(s.code||s.name!=='.rodata')spare(s)
    }
  }
  const define=u=>{for(const y of u.sym)if(y.global&&y.n&&y.n<0xff00){const s=u.used.find(x=>x.n===y.n);if(s&&s.at!==undefined&&!s.id)globals.set(y.name,s.at+y.at)}}
  units.forEach(define)
  const value=(u,y,kind,w,at)=>{
    if(y.n&&y.n<0xff00){const s=u.used.find(x=>x.n===y.n);assert(s,'Odd section for '+y.name);return s.at===undefined?null:s.at+y.at}
    if(y.n===0xfff2){if(!globals.has(y.name)){next=align(next,16);globals.set(y.name,next);next+=y.size;assert(next<=END,'Spare memory is full')}return globals.get(y.name)}
    const m=/^(FUN|D|DAT)_([0-9a-fA-F]{8})$/.exec(y.name);if(m)return parseInt(m[2],16)
    if(globals.has(y.name))return globals.get(y.name)
    const im=L.image(u.program)
    if(y.name.startsWith('OVL_'))return Number(require('./extended/stage-imports.cjs').resolve(im,y.name,kind,w))
    if(y.name.startsWith('EE_'))return Number(require('./extended/ee-layout.cjs').resolve(im,'',y.name,kind,w))
    if(y.name.startsWith('VU_'))return require('./extended/vu-symbols.cjs').resolve(im,y.name).offset
    if(guess)return 0
    throw Error(u.file+': '+y.name+' does not exist')
  }
  // Returns the finished bytes, or null while a constant it needs has no address.
  const bytes=(u,s)=>{
    const d=Buffer.from(s.data);let hi=[],open=false
    for(const r of s.rel){
      const w=d.readUInt32LE(r.at),v=value(u,r.s,r.kind,w,s.at);if(v===null){open=true;continue}
      if(r.kind===2)d.writeUInt32LE((w+v)>>>0,r.at)
      else if(r.kind===4){const x=(w&0x3ffffff)*4+v;assert(!(x&3)&&x<0x10000000);d.writeUInt32LE(((w&0xfc000000)|(x>>>2))>>>0,r.at)}
      else if(r.kind===5)hi.push([r.at,w,v])
      else if(r.kind===6){const low=(w<<16)>>16;for(const [a,x,y] of hi.splice(0)){const z=(((x&0xffff)<<16)+low+y)>>>0;d.writeUInt32LE(((x&0xffff0000)|(((z+0x8000)>>>16)&0xffff))>>>0,a)}
        d.writeUInt32LE(((w&0xffff0000)|((v+low)&0xffff))>>>0,r.at)}
      else assert.fail('Relocation type '+r.kind)
    }
    if(open)return null
    assert(!hi.length,'Unpaired address in '+u.file);return d
  }
  // A constant or jump table that is the same as the original's stays there.
  for(const u of units){let from=0;for(const s of u.used.filter(x=>x.at===undefined)){
    const d=bytes(u,s),i=d?u.tags.findIndex((t,k)=>k>=from&&original(u.program,t,d.length).equals(d)):-1
    if(i<0)spare(s);else{s.at=u.tags[i];s.same=true;from=i+1}
  }}
  units.forEach(define)
  const writes=[],changed=[]
  for(const u of units)for(const s of u.used){
    const d=bytes(u,s);assert(d)
    if(s.id){
      if(!s.moved&&original(u.program,s.home,d.length).equals(d)&&(d.length===s.room||original(u.program,s.home+d.length,s.room-d.length).every(x=>!x)))continue
      changed.push({file:u.file,program:u.program,id:s.id,name:title(s.id,u.program),bytes:d.length,room:s.room,at:s.moved?'0x'+hex(s.at):undefined})
      const home=Buffer.alloc(s.room);if(s.moved)home.writeUInt32LE((0x08000000|(s.at>>>2))>>>0,0);else d.copy(home)
      writes.push({program:u.program,at:s.home,data:home});if(s.moved)writes.push({program:null,at:s.at,data:d})
    }else if(s.moved){writes.push({program:null,at:s.at,data:d});if(s.code)changed.push({file:u.file,name:s.fn,bytes:d.length,new:true,at:'0x'+hex(s.at)})}
  }
  return {writes,changed,used:next===FIRST?0:next-FIRST}
}
// The names of the functions whose text differs between two versions of a file.
function edited(before,after){
  const f=t=>{const p=L.split(t).pieces,m=new Map(),rest=[];for(const x of p){const n=x.kind==='def'?/([A-Za-z_]\w*)\s*\([^{]*$/.exec(x.code.slice(0,x.code.indexOf('{')))?.[1]:0;if(n)m.set(n,L.norm(x.text));else if(L.norm(x.text))rest.push(L.norm(x.text))}return {m,rest:rest.join('\n')}}
  const a=f(before),b=f(after);return a.rest===b.rest?new Set([...b.m].filter(([n,t])=>a.m.get(n)!==t).map(x=>x[0])):null
}
function build(name){
  assert.match(name,/^[\w-]+$/,'A mod name has letters, digits, - and _ only')
  const dir=path.join(root,'mods',name),out=path.join(root,'build/mods',name);assert(fs.existsSync(dir),'No folder mods/'+name)
  // A build that fails must not leave an older one behind.
  fs.rmSync(out,{recursive:true,force:true})
  const mine=walk(dir).map(f=>slash(path.relative(dir,f))),headers=mine.filter(f=>/^include\/.*\.h$/.test(f)),same=f=>fs.existsSync(path.join(src,f))&&fs.readFileSync(path.join(src,f)).equals(fs.readFileSync(path.join(dir,f)))
  for(const f of mine)if(!headers.includes(f)&&!/\.c$/.test(f)&&!/\.(md|txt)$/.test(f))assert.fail('Only .c and include/*.h files can be changed: '+f)
  let include=path.join(src,'include'),temporary
  const files=new Set(mine.filter(f=>/\.c$/.test(f)&&!same(f)))
  if(headers.some(f=>!same(f))){
    temporary=include=fs.mkdtempSync(path.join(__dirname,'tmp/mod-'));fs.cpSync(path.join(src,'include'),include,{recursive:true});for(const f of headers)fs.copyFileSync(path.join(dir,f),(fs.mkdirSync(path.dirname(path.join(include,f.slice(8))),{recursive:true}),path.join(include,f.slice(8))))
    // Every file that includes a changed header, also through another header.
    const hit=new Set(headers.filter(f=>!same(f)).map(f=>f.slice(8))),uses=t=>[...t.matchAll(/#\s*include\s*["<]([^">]+)/g)].some(m=>hit.has(m[1])||hit.has(slash(path.normalize(m[1]))))
    const all=walk(include).map(f=>slash(path.relative(include,f)));for(let n=-1;n!==hit.size;){n=hit.size;for(const f of all)if(!hit.has(f)&&uses(fs.readFileSync(path.join(include,f),'utf8')))hit.add(f)}
    for(const f of walk(src).map(x=>slash(path.relative(src,x))))if(/^(game|stages)\/.*\.c$/.test(f)&&!mine.includes(f)&&uses(fs.readFileSync(path.join(src,f),'utf8')))files.add(f)
  }
  const room=JSON.parse(fs.readFileSync(path.join(__dirname,'organise/environment.json'))),units=[]
  try{for(const file of [...files].sort()){
    const old=fs.existsSync(path.join(src,file)),at=mine.includes(file)?path.join(dir,file):path.join(src,file),read=p=>fs.readFileSync(p,'utf8').replace(/\r\n/g,'\n')
    if(old&&(!/^(game|stages)\//.test(file)||/\/separate\//.test(file)||/\/[0-9a-f]{8}\.c$/.test(file)))assert.fail('This kind of file cannot be changed yet: '+file)
    const text=read(at),program=programOf(file),list=old?edited(read(path.join(src,file)),text):null
    let best
    // Now and then the compiler orders constants differently. Keep the version
    // in which the fewest functions changed that nobody edited.
    for(let t=0;t<(old?TRIES:1);t++){
      const c=L.compile(text,include,room[file]);assert(!c.errors,file+' does not compile:\n'+c.errors)
      const u={file,program,text,object:c.object};let extra=0
      if(old&&list)extra=link([{...u}],true).changed.filter(c=>!c.new&&!list.has(c.name)&&!list.has('FUN_'+c.id)).length
      if(!best||extra<best.extra)best={u,extra};if(!extra)break
    }
    units.push(best.u)
  }}finally{L.done();if(temporary)fs.rmSync(temporary,{recursive:true,force:true})}
  const {writes,changed,used}=link(units)
  // Start from the original files and write only what changed.
  const cat=require('./extended/build.cjs'),game=new Map([[PROGRAM,{im:cat.main,out:Buffer.from(cat.main.raw)}]]);for(const [k,im] of cat.stages)game.set('overlay/'+k+'.bin',{im,out:Buffer.from(im.raw)})
  for(const w of writes)if(w.program){const g=game.get(w.program),p=w.at-g.im.start+g.im.offset;w.data.copy(g.out,p)}
  if(used){
    const g=game.get(PROGRAM),b=g.out,seg=Buffer.alloc(align(used,16));for(const w of writes)if(!w.program)w.data.copy(seg,w.at-FIRST)
    // The start-up loop clears memory up to its end address.
    const p=0x100120-g.im.start+g.im.offset;assert.equal(b.readUInt32LE(p),0x3c0301fa);assert.equal(b.readUInt32LE(p+8),0x24630000)
    b.writeUInt32LE((0x3c030000|((SPARE+0x8000)>>>16))>>>0,p);b.writeUInt32LE((0x24630000|(SPARE&0xffff))>>>0,p+8)
    const n=b.readUInt16LE(44),h=b.readUInt32LE(28)+32*n,at=align(b.length,128)+16;assert(h+32<=0x580&&b.subarray(h,h+32).every(x=>!x),'No room for another segment')
    ;[1,at,FIRST,FIRST,seg.length,seg.length,7,16].forEach((x,i)=>b.writeUInt32LE(x,h+4*i));b.writeUInt16LE(n+1,44)
    g.out=Buffer.concat([b,Buffer.alloc(at-b.length),seg])
  }
  const files_=[]
  for(const [n,g] of game){const f=path.join(out,n);fs.mkdirSync(path.dirname(f),{recursive:true});fs.writeFileSync(f,g.out);if(!g.out.equals(g.im.raw))files_.push(n)}
  const report={mod:name,built:new Date().toISOString(),compiled:units.map(u=>u.file),changedGameFiles:files_,changed,spareUsed:used,spareFree:END-FIRST-used,sha256:sha(game.get(PROGRAM).out)}
  fs.writeFileSync(path.join(out,'report.json'),JSON.stringify(report,null,1)+'\n')
  return {out,report}
}
module.exports={build,link,programOf,SPARE,END}
if(require.main===module){
  const name=process.argv[2];assert(name&&!name.startsWith('-'),'usage: node sh3/mod.cjs NAME [--disc]')
  try{
    const {out,report:r}=build(name)
    for(const c of r.changed)console.log((c.new?'New:     ':c.at?'Moved:   ':'Changed: ')+c.name+', '+c.bytes+' bytes'+(c.room?' of '+c.room:'')+(c.at?', at '+c.at:''))
    if(!r.changed.length)console.log('Nothing differs from the original game')
    console.log('Spare memory: '+r.spareUsed+' bytes used, '+r.spareFree+' free');console.log('Written to '+slash(path.relative(root,out)))
    if(process.argv.includes('--disc')){const d=path.join(root,'build/disc/game.iso');require('./disc.cjs').write(out,d);console.log('Disc image: build/disc/game.iso')}
  }catch(e){console.error(e.message);process.exitCode=1}
}
