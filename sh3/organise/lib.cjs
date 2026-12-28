// Shared parts of the merge step: reads single-function C files, joins them
// into one source file, compiles that file and compares every function in it
// with the original game. The verifier, receipts and credited sources are
// only read.
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict')
const {spawnSync}=require('node:child_process')
const {catalog,fromImage,hex,sha}=require('../extended/inventory.cjs')
const {readUnit}=require('../extended/unit-link.cjs')
const {toAddresses}=require('../names/symbols.cjs')
const root=path.resolve(__dirname,'../..'),src=path.join(root,'sh3/full/single'),helpers=path.join(src,'include/ps2-helpers')
const compiler='c894c769efbce7938f7c334ee408e6e3c1fae2da033e02cbdecfe9f88210f236'
const exe=require('../paths.cjs').mwcc
const headerOf=new Map(),helperNames=[]
for(const h of fs.readdirSync(helpers))for(const m of fs.readFileSync(path.join(helpers,h),'utf8').matchAll(/\b(sh3_\w+)\s*\(/g)){if(!headerOf.has(m[1]))headerOf.set(m[1],new Set());headerOf.get(m[1]).add(h)}
const imageCache=new Map();let cat
function image(program){cat??=require('../extended/build.cjs');return program==='SLUS_206.22'?cat.main:cat.stages.get(program.slice(8,-4))}
function fnRecord(program,id){const im=image(program);return im.functions.get(id)||(im===cat.main?cat.found.functions.get(id):undefined)}
const WORD=/[A-Za-z_]\w*/g
const KEY=new Set('auto break case char const continue default do double else enum extern float for goto if inline int long register return short signed sizeof static struct switch typedef union unsigned void volatile while __int128 __inline __inline__'.split(' '))
// Blank comments and strings, keeping every position.
function mask(t){return t.replace(/\/\*[\s\S]*?\*\/|\/\/[^\n]*|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'/g,m=>m.replace(/[^\n]/g,' '))}
const norm=s=>mask(s.replace(/"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'/g,m=>'__s'+Buffer.from(m).toString('hex'))).replace(/\s+/g,' ').replace(/ ?([^\w ]) ?/g,'$1').trim()
// Split a file into its top-level pieces. A piece keeps the comments above it.
function split(text){
  const m=mask(text),out=[];let start=0,i=0,depth=0
  const push=(end,kind)=>{out.push({text:text.slice(start,end),code:m.slice(start,end),kind});start=end}
  let brace=-1
  while(i<m.length){
    const c=m[i]
    if(c==='#'&&depth===0&&!m.slice(start,i).trim()){let e=i;do{e=m.indexOf('\n',e+1)}while(e>0&&/\\\r?$/.test(m.slice(m.lastIndexOf('\n',e-1)+1,e)));if(e<0)e=m.length;if(/^#\s*if/.test(m.slice(i))){const x=/\n[ \t]*#\s*endif[^\n]*/.exec(m.slice(i));assert(x,'Open #if');e=i+x.index+x[0].length}i=e;push(e,'pre');continue}
    if('({['.includes(c)){if(c==='{'&&depth===0)brace=i;depth++}
    else if(')}]'.includes(c)){depth--;if(c==='}'&&depth===0){const head=m.slice(start,brace);if(/\)\s*$/.test(head)&&!/=/.test(head)&&!/\btypedef\b/.test(head)){i++;push(i,'def');continue}}}
    else if(c===';'&&depth===0){i++;push(i,'decl');continue}
    i++
  }
  const tail=text.slice(start);assert(!m.slice(start).trim(),'Unparsed end: '+m.slice(start).trim().slice(0,80));return {pieces:out,tail}
}
const enumNames=code=>[...code.matchAll(/\benum\b[^{;]*\{([^}]*)\}/g)].flatMap(e=>e[1].split(',').map(s=>/^\s*(\w+)/.exec(s)?.[1]).filter(Boolean))
function describe(p){
  const c=p.code.replace(/__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)/g,m=>' '.repeat(m.length)).trim()
  if(p.kind==='pre'){const d=[...c.matchAll(/^[ \t]*#\s*define\s+(\w+)/gm)].map(x=>x[1]);assert(d.length,'Unsupported directive '+c.slice(0,50));p.type='type';p.names=d;p.guard=/^#\s*if/.test(c);return p}
  if(p.kind==='def'){
    const head=c.slice(0,c.indexOf('{')),fn=/\b(\w+)\s*\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)\s*$/.exec(head)
    assert(fn,'Unreadable function head '+head.slice(0,80));p.names=[fn[1]];p.type=/^FUN_[0-9a-f]{8}$/.test(fn[1])?'function':'helper';p.head=head.trim();return p
  }
  if(!c.replace(/;/g,'').trim()){p.type='empty';p.names=[];return p}
  const body=c.replace(/;$/,'').trim();let flat=body,prev;do{prev=flat;flat=flat.replace(/\{[^{}]*\}/g,' @ ')}while(prev!==flat)
  const names=[...body.matchAll(/\b(?:struct|union|enum)\s+(\w+)\s*\{/g)].map(m=>m[1])
  if(/^typedef\b/.test(flat)){
    const fp=/\(\s*\*+\s*(?:const\s+)?(\w+)\s*(?:\[[^\]]*\]\s*)*\)\s*\(/.exec(flat)
    if(fp)names.push(fp[1]);else{const f=/^typedef\s+\S+(?:\s|\*)+(?:.*[\s*])?(\w+)\s*\(/.exec(flat);if(f)names.push(f[1]);else{
      const parts=flat.split(',');for(const q of parts){const n=/(\w+)\s*(?:\[[^\]]*\]\s*)*(?:__attribute__.*)?$/.exec(q.trim());assert(n,'Unreadable typedef '+flat);names.push(n[1])}}}
    p.type='type';p.names=[...new Set([...names,...enumNames(body)])];return p
  }
  if(/^(?:struct|union|enum)\s+\w+\s*$/.test(flat)){p.type='type';p.names=[flat.trim().split(/\s+/).pop()];return p}
  if(/^(?:struct|union|enum)\b(?:\s+\w+)?\s*@\s*$/.test(flat)){p.type='type';p.names=[...new Set([...names,...enumNames(body)])];return p}
  if(flat.includes('@')&&!/=/.test(flat)){const n=/(\w+)\s*(?:\[[^\]]*\]\s*)*$/.exec(flat);assert(n&&!flat.includes(','),'Type and variable together '+flat.slice(0,80));p.type='extern';p.decls=[{name:n[1],text:p.text.replace(/;\s*$/,'').replace(/^\s+/,'')}];p.names=[n[1]];return p}
  // Declarations. Split simple lists such as "extern int D_1, D_2;".
  const isData=/=/.test(flat)||/^static\b/.test(flat)&&!/\(/.test(flat)
  if(isData){const n=/(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=|$)/.exec(flat);assert(n);p.type='helper';p.names=[n[1]];return p}
  const parts=[];let d=0,s=0;for(let i=0;i<=body.length;i++){const ch=body[i];if('([{'.includes(ch)&&ch)d++;else if(')]}'.includes(ch)&&ch)d--;else if((ch===','||i===body.length)&&d===0){parts.push(body.slice(s,i));s=i+1}}
  const base=parts.length>1?parts[0].slice(0,parts[0].search(/[\s*(]*\b(?:const\s+|volatile\s+)?(?:(?:FUN|D|DAT|OVL|VU)_[0-9a-fA-F]|EE_[A-Z])/)):''
  p.type='extern';p.decls=parts.map((q,i)=>{const t=(i?base+' '+q.trim():q.trim()).replace(/\s+/g,' ')
    const n=/\b((?:FUN|D|DAT|OVL|EE|VU)_\w+)\b/.exec(t)||/(\w+)\s*(?:\(|\[|$)/.exec(t);assert(n,'Unreadable declaration '+t);return {name:n[1],text:(/^extern\b/.test(t)?'':'extern ')+t}})
  p.names=p.decls.map(x=>x.name);return p
}
const idents=code=>new Set(code.match(WORD)||[])
// Parameter names do not change a declaration.
function plainDecl(t,types){
  return norm(t).replace(/([(,])([^(),]+)(?=[,)])/g,(all,b,p)=>{const w=/^(.*?)([A-Za-z_]\w*)((?:\[[^\]]*\])*)$/.exec(p);if(!w||KEY.has(w[2])||types.has(w[2])&&!/\w ?\*?$/.test(w[1].replace(/\b(const|volatile|struct|union|enum)\b ?/g,'')))return all;const before=w[1].replace(/\b(const|volatile)\b/g,'').trim();return before?b+w[1].trim()+w[3]:all}).replace(/^extern /,'')
}
function rename(text,map){
  if(!map.size)return text
  const m=mask(text);let out='',at=0
  for(const x of m.matchAll(WORD)){const to=map.get(x[0]);if(!to)continue;const before=m.slice(0,x.index);if(/(\.|->)\s*$/.test(before)&&!/\.\.\.\s*$/.test(before))continue
    out+=text.slice(at,x.index)+to;at=x.index+x[0].length}
  return out+text.slice(at)
}
function load(f){
  // f: {program,id,file,options}
  let text=f.text0??fs.readFileSync(path.join(src,f.file),'utf8').replace(/^\ufeff/,'').replace(/\r\n/g,'\n')
  text=text.replace(/\bcandidate\b(?=\s*\()/g,'FUN_'+f.id)
  if(!split(text).pieces.map(describe).some(p=>p.kind==='def'&&(p.names[0]==='FUN_'+f.id||f.sections?.includes(p.names[0].slice(4))))){
    const d=split(text).pieces.map(describe).filter(p=>p.type==='helper'&&p.kind==='def'&&!/\b(static|inline)\b/.test(p.head));assert.equal(d.length,1,'No definition of its own')
    text=rename(text,new Map([[d[0].names[0],'FUN_'+f.id]]))
  }
  const {pieces,tail}=split(text);pieces.forEach(describe)
  const helpers=new Set(pieces.filter(p=>p.type==='helper').flatMap(p=>p.names));for(const p of pieces)if(p.type==='extern'&&p.names.every(n=>helpers.has(n)))p.type='helper'
  return {...f,text,pieces,tail}
}
// The same function as another file spelled it. A caller can depend on that
// spelling, and both have to give the original bytes.
function respell(x,f){
  const wanted='FUN_'+x.id,def=f.dropped.find(p=>p.names[0]===wanted);if(!def)return null
  const keep=new Set([wanted]),q=[def];while(q.length)for(const n of idents(q.pop().code)){const p=f.dropped.find(p=>p.names[0]===n);if(p&&!keep.has(n)){keep.add(n);q.push(p)}}
  const text0=f.pieces.filter(p=>p.type!=='function'||keep.has(p.names[0])).filter(p=>p.type!=='helper'||new RegExp('\\b'+p.names[0]+'\\b').test(def.code)).map(p=>p===def?p.text.replace(/\bstatic\s+(inline\s+)?/,''):p.text).join('').replace(/\/\*\s*SH3_(RODATA|CONTEXT)[^*]*\*\/\s*/g,'')
  return {...load({program:x.program,id:x.id,file:x.file,bytes:x.bytes,compiler:x.compiler,options:x.options,pragmas:x.pragmas,sections:x.sections,text0}),from:f.id}
}
// Types of the parameters and result in a prototype, or null if it is unusual.
function shape(decl){
  const m=/^\s*(?:extern\s+|static\s+|inline\s+)*([\w\s*]+?)\s*\bFUN_[0-9a-f]{8}\s*\(([^()]*)\)\s*;?\s*$/.exec(decl);if(!m)return null
  const type=t=>{t=t.trim().replace(/\s+/g,' ');const w=/^(.*[\s*])([A-Za-z_]\w*)$/.exec(t);if(w&&!KEY.has(w[2])&&!/^((const|volatile|struct|unsigned|signed|union|enum)\s*)+$/.test(w[1]))t=w[1].trim();return t.replace(/\s*\*\s*/g,' *').replace(/\* \*/g,'**')}
  if(!m[2].trim()||/\.\.\.|\[/.test(m[2]))return null
  return {result:type(m[1]+' x'),params:m[2].trim()==='void'?[]:m[2].split(',').map(type)}
}
// Call a function through its real prototype: cast the arguments that this
// caller typed differently. Returns null when that is not possible.
function castCalls(text,name,was,is){
  const a=shape(was),b=shape(is);if(!a||!b||a.params.length!==b.params.length||a.result!==b.result&&(!/\*/.test(a.result)||!/\*/.test(b.result)))return null
  let out='',m=mask(text),i=0,ok=true;const re=new RegExp('\\b'+name+'\\b','g')
  const go=(lo,hi)=>{let o='',at=lo;re.lastIndex=lo
    for(let x;(x=re.exec(m))&&x.index<hi;){
      let k=x.index+name.length;while(/\s/.test(m[k]))k++
      if(m[k]!=='('){ok=false;return ''}
      let depth=0,e=k;const cut=[k];for(;e<hi;e++){if('([{'.includes(m[e]))depth++;else if(')]}'.includes(m[e])){if(!--depth)break}else if(m[e]===','&&depth===1)cut.push(e)}
      cut.push(e);if(a.params.length?cut.length!==a.params.length+1:/\S/.test(m.slice(k+1,e))){ok=false;return ''}
      o+=text.slice(at,x.index)+(a.result!==b.result?'('+a.result+')':'')+text.slice(x.index,k)+'('
      for(let q=0;q<a.params.length;q++){const lo2=cut[q]+1,hi2=cut[q+1],keep=re.lastIndex;let v=go(lo2,hi2);re.lastIndex=keep
        if(a.params[q]!==b.params[q]&&/\*/.test(a.params[q])!==/\*/.test(b.params[q])&&/float|double/.test(a.params[q]+b.params[q])){ok=false;return ''}
        if(a.params[q]!==b.params[q]&&/\*/.test(a.params[q]+b.params[q])){const lead=/^\s*/.exec(v)[0],body=v.trim();v=lead+'('+b.params[q]+')'+(/^[\w.]+$|^&?[\w.]+(->[\w.]+)*$/.test(body)?body:'('+body+')')}
        o+=(q?',':'')+v}
      o+=')';at=e+1;re.lastIndex=at
    }
    return o+text.slice(at,hi)}
  out=go(0,text.length);return ok?out:null
}
// Join loaded functions. Returns source text and a line map to blame errors.
function join(files,title,early=new Set()){
  const canon=new Map(),typeOut=[],own=new Set(files.map(f=>f.id)),used=new Set(['main'])
  const externs=new Map(),headers=new Set()
  for(const f of files){
    f.defs=f.pieces.filter(p=>p.type==='function'&&(p.names[0].slice(4)===f.id||f.sections?.includes(p.names[0].slice(4))))
    f.dropped=f.pieces.filter(p=>p.type==='function'&&!f.defs.includes(p))
    assert(f.defs.length,'No definition of its own in '+f.id)
    for(const p of f.pieces)for(const n of idents(p.code))if(headerOf.has(n)&&!f.pieces.some(q=>q.type==='helper'&&q.names.includes(n)))for(const h of f.headers||headerOf.get(n))if(headerOf.get(n).has(h))headers.add(h)
    const local=new Map();for(const p of f.pieces)if(p.type==='type'||p.type==='helper')for(const n of p.kind==='pre'&&!p.guard&&/^[a-z]/.test(p.names[0])?[]:p.names){if(!local.has(n))local.set(n,[]);local.get(n).push(p)}
    const decls=new Map();for(const p of f.pieces)if(p.type==='extern')for(const d of p.decls)decls.set(d.name,norm(d.text))
    const sig=(n,seen)=>{if(seen.has(n))return '^'+[...seen].indexOf(n);seen=new Set(seen).add(n);return local.get(n).map(p=>norm(p.text)+'{'+[...idents(p.code)].filter(x=>x!==n&&local.has(x)).map(x=>x+'='+sig(x,seen)).join(';')+[...idents(p.code)].filter(x=>decls.has(x)).map(x=>decls.get(x)).join(';')+'}').join('|')}
    // Names introduced by one piece, such as a tag and its typedef, move together.
    const group=new Map(),parent=n=>{while(group.get(n)!==n)n=group.get(n);return n}
    for(const n of local.keys())group.set(n,n)
    for(const p of f.pieces)if((p.type==='type'||p.type==='helper')&&local.has(p.names[0]))for(const n of p.names)group.set(parent(n),parent(p.names[0]))
    const sets=new Map();for(const n of local.keys()){const r=parent(n);if(!sets.has(r))sets.set(r,[]);sets.get(r).push(n)}
    f.map=new Map();const skip=new Set()
    for(const ns of sets.values()){
      const s=ns.map(n=>sha(Buffer.from(sig(n,new Set())))).join()+ns.join();const have=canon.get(s)
      if(have){for(const n of ns)if(have.get(n)!==n)f.map.set(n,have.get(n));for(const p of f.pieces)if(p.names.some(n=>ns.includes(n))&&(p.type==='type'||p.type==='helper'))skip.add(p);continue}
      const m=new Map();const clash=ns.some(n=>used.has(n));for(const n of ns){let to=clash?n+'_'+f.id.slice(2):n;while(used.has(to))to+='_';used.add(to);m.set(n,to);if(to!==n)f.map.set(n,to)}
      canon.set(s,m)
    }
    f.skip=skip
  }
  const types=new Set(used),count=new Map()
  for(const f of files){
    const mac=new Map();for(const p of f.pieces)if(p.kind==='pre')for(const n of p.names)mac.set(n,[...idents(p.code)])
    f.uses=p=>{const s=idents(p.code),q=[...s];while(q.length)for(const n of mac.get(q.pop())||[])if(!s.has(n)){s.add(n);q.push(n)}return s}
    f.needs=f.dropped.map(p=>p.names[0].slice(4))
  }
  for(const f of files){
    f.externs=new Map()
    const add=(name,text,param)=>{const t=rename(text,f.map).replace(/^\s*extern\s+static\b/,'extern');f.externs.set(name,{text:t.replace(/\s+/g,' ').trim(),key:plainDecl(t,types)})}
    for(const p of f.dropped)add(p.names[0],'extern '+p.head.replace(/^((static|extern|inline)\s+)+/,''))
    for(const p of f.pieces)if(p.type==='extern')for(const d of p.decls)add(d.name,d.text)
    const usesOf=new Set(f.pieces.filter(p=>p.type==='function'||p.type==='helper').flatMap(p=>[...f.uses(p)]))
    f.implicit=[...usesOf].filter(n=>/^FUN_[0-9a-f]{8}$/.test(n)&&!f.externs.has(n)&&!f.defs.some(p=>p.names[0]===n))
    for(const n of f.implicit)f.externs.set(n,{text:'extern int '+n+'()',key:'int '+n+'()'})
    for(const n of [...f.externs.keys()])if(!usesOf.has(n))f.externs.delete(n)
  }
  // The definition decides the shared declaration, otherwise the most common form.
  const defined=new Map();for(const f of files)for(const p of [...f.dropped,...f.defs]){if(f.dropped.includes(p)&&(defined.has(p.names[0])))continue;const t='extern '+rename(p.head,f.map).replace(/^\s*((extern|inline|static)\s+)+/,'').replace(/\s+/g,' ');defined.set(p.names[0],{text:t,key:plainDecl(t,types),f})}
  for(const f of files)for(const [n,d] of f.externs){if(!count.has(n))count.set(n,new Map());const c=count.get(n);if(!c.has(d.key))c.set(d.key,{n:0,text:d.text,key:d.key});c.get(d.key).n++}
  const shared=new Map();for(const [n,c] of count){const best=[...c.values()].sort((a,b)=>b.n-a.n)[0];const d=defined.get(n);shared.set(n,d||(c.size>1&&/^(D|DAT)_/.test(n)?{key:null}:best))}
  const own2=new Set(files.flatMap(f=>f.defs.map(p=>p.names[0])))
  const lines=[],blame=[];const emit=(t,f)=>{for(const l of t.split('\n')){lines.push(l.replace(/\s+$/,''));blame.push(f)}}
  emit(title,null);emit('',null)
  for(const h of [...headers].sort())emit('#include "ps2-helpers/'+h+'"',null)
  if(headers.size)emit('',null)
  const tidy=t=>t.replace(/^\s*\n/,'').replace(/\s+$/,'')
  const local=p=>p.kind==='pre'&&!p.guard&&/^[a-z]/.test(p.names[0])
  for(const f of files)for(const p of f.pieces)if(p.type==='type'&&!f.skip.has(p)&&!local(p)){const t=tidy(rename(p.text,f.map));emit(t.replace(/\/\*\s*SH3_(RODATA|CONTEXT)[^*]*\*\/\s*/g,''),f)}
  emit('',null)
  for(const n of [...shared.keys()].filter(n=>shared.get(n).key).sort((a,b)=>a.replace(/^\w+?_/,'').localeCompare(b.replace(/^\w+?_/,''))))emit((early.statics?.has(n.slice(4))||!own2.has(n)&&files.some(f=>f.dropped.some(p=>p.names[0]===n))?shared.get(n).text.replace(/^extern /,'static '):shared.get(n).text)+';',shared.get(n).f||files.find(f=>f.externs.get(n)?.key===shared.get(n).key))
  let conflicts=0
  // The compiler uses what it knows about functions above the current one.
  // Bodies a function needs come first, and one that matched without such
  // knowledge ("early") goes above the functions it calls.
  const byId=new Map(files.flatMap(f=>f.defs.map(p=>[p.names[0].slice(4),f]))),above=new Map(files.map(f=>[f,new Set(f.needs.map(n=>byId.get(n)).filter(x=>x&&x!==f))]))
  for(const f of files)if(early.has(f.id))for(const n of new Set(f.defs.flatMap(p=>[...f.uses(p)]))){const x=/^FUN_/.test(n)&&byId.get(n.slice(4));if(x&&x!==f&&!f.needs.includes(x.id)&&(!early.only?.get(f.id)||early.only.get(f.id).has(x.id)))above.get(x).add(f)}
  const order=[],mark=new Set();const visit=f=>{if(mark.has(f))return;mark.add(f);for(const x of above.get(f))visit(x);order.push(f)};files.filter(f=>early.has(f.id)).forEach(visit);files.forEach(visit)
  const copied=new Set(),priv=early.statics||new Map()
  for(const f of order){
    const tags=[...f.text.matchAll(/\/\*\s*SH3_RODATA\s+0x[\da-fA-F]{8}\s*\*\//g)].map(m=>m[0]);emit('',f)
    for(const t of tags)emit(t,f)
    const small=f.pieces.filter(local);for(const p of small)emit(tidy(rename(p.text,f.map)),f)
    const pragmas=f.pragmas||[];for(const [k,v] of pragmas)emit('#pragma '+k+' '+v,f)
    for(const p of f.pieces)if(f.defs.includes(p)||p.type==='helper'&&!f.skip.has(p)||f.dropped.includes(p)&&!byId.has(p.names[0].slice(4))&&!copied.has(p.names[0])){
      const copy=f.dropped.includes(p);if(copy)copied.add(p.names[0])
      let t=tidy(rename(p.text,f.map)).replace(/\/\*\s*SH3_(RODATA|CONTEXT)[^*]*\*\/\s*/g,'')
      const uses=f.uses(p),differs=[...f.externs].filter(([n,d])=>uses.has(n)&&shared.get(n).key!==d.key)
      if(copy&&!/^\s*(?:static|extern)\b/.test(mask(t)))t=t.replace(/^((?:\s|\/\*[\s\S]*?\*\/)*)/,'$1static ')
      if(f.defs.includes(p)&&priv.has(p.names[0].slice(4))&&!/\bstatic\b/.test(p.head))t=t.replace(/^((?:\s|\/\*[\s\S]*?\*\/|\/\/[^\n]*\n)*)/,'$1'+priv.get(p.names[0].slice(4))+' ')
      if(early.casts?.has(f.id)&&p.kind==='def')for(const x of differs.slice()){
        const n=x[0];if(!/^FUN_/.test(n)||!byId.has(n.slice(4))||byId.get(n.slice(4))===f)continue
        const at=mask(t).indexOf('{'),c=castCalls(t.slice(at),n,x[1].text,shared.get(n).text);if(c!==null){t=t.slice(0,at)+c;differs.splice(differs.indexOf(x),1)}}
      if(differs.length&&p.kind==='def'){conflicts+=differs.length;const at=mask(t).indexOf('{')+1;t=t.slice(0,at)+'\n'+differs.map(([,d])=>'    '+d.text+';').join('\n')+t.slice(at)}
      emit(t,f)
    }
    for(const [k] of pragmas)emit('#pragma '+k+' reset',f)
    for(const n of new Set(small.flatMap(p=>p.names)))emit('#undef '+n,f)
  }
  return {source:lines.join('\n').replace(/\n{3,}/g,'\n\n')+'\n',raw:lines.join('\n')+'\n',blame,conflicts,types:types.size-1}
}
let dir
// The compiler orders some float constants differently from run to run, and how
// often depends on the size of its environment. The size is therefore fixed: P
// makes up for a shorter include path, and a file can ask for more room in
// environment.json. This never touches the comparison with the original bytes.
const PATH_SIZE=51
const environment=(include='',room=0)=>process.env.COMPILE_ENV==='full'?process.env:{SystemRoot:process.env.SystemRoot,P:'x'.repeat(Math.max(0,PATH_SIZE-include.length+(+process.env.COMPILE_PAD||room)))}
let linked
function compile(source,include=path.join(src,'include'),room=0){
  assert.equal(imageCache.exe??=sha(fs.readFileSync(exe)),compiler,'Unexpected compiler')
  dir??=fs.mkdtempSync(path.join(__dirname,'../tmp/merge-'))
  const c=path.join(dir,'unit.c'),o=path.join(dir,'unit.o');fs.rmSync(o,{force:true})
  // Includes are spelled from the include folder, as in the published tree.
  fs.writeFileSync(c,source)
  // The compiler sees the headers under one short name, wherever the tree is.
  if(process.env.COMPILE_ENV!=='full'){if(linked!==include){fs.rmSync(path.join(dir,'inc'),{recursive:true,force:true});fs.cpSync(include,path.join(dir,'inc'),{recursive:true});linked=include}include='inc'}
  const r=spawnSync(exe,['-c','-O3,p','-sym=off,noelf','-sdatathreshold','0','-i',include,'unit.c'],{cwd:dir,encoding:'utf8',timeout:60000,windowsHide:true,env:{...environment(include,room),MWCIncludes:include}})
  if(r.error)throw r.error
  return r.status===0&&fs.existsSync(o)?{object:toAddresses(fs.readFileSync(o))}:{errors:r.stdout+r.stderr}
}
function done(){if(dir)fs.rmSync(dir,{recursive:true,force:true})}
// One tracked function can hold two: a small one that jumps into the next.
// The verifier's own rule says where they divide, and both must be here in full.
function wholeTail(im,id,size,o,source){
  for(const m of source.matchAll(/\/\*\s*SH3_TAIL_ENTRY\s+0x[\da-f]{8}\s*\*\//g)){
    let parts;try{parts=require('../extended/tail-entries.cjs').boundaries(im,id,Buffer.from(m[0]))}catch{continue}
    const next=o.code.find(x=>x.id===parts[1].id);if(parts[0].ref.length===size&&next&&next.data.length===parts[1].ref.length)return true
  }
  return false
}
// Place every function at its own address and compare all bytes. take receives
// the linked bytes as compiled: (address, bytes, whether it is a table).
function compare(object,source,program,take=()=>{}){
  const im=image(program),o=readUnit(object,1),result=new Map(),tags=[...source.matchAll(/\/\*\s*SH3_RODATA\s+(0x[\da-fA-F]{8})\s*\*\//g)].map(m=>Number(m[1]))
  const tableError=tags.length!==o.ro.length?`${o.ro.length} tables, ${tags.length} table comments`:null
  o.ro.forEach((s,i)=>s.at=tags[i]??0)
  const place=(s,k,off,word)=>{
    if(s.n===0||s.n===0xfff1){
      const m=/^(FUN|D|DAT)_([0-9a-fA-F]{8})$/.exec(s.name);if(m)return parseInt(m[2],16)
      if(s.name.startsWith('OVL_'))return Number(require('../extended/stage-imports.cjs').resolve(im,s.name,k,word))
      if(s.name.startsWith('EE_'))return Number(require('../extended/ee-layout.cjs').resolve(im,off.id,s.name,k,word))
      if(s.name.startsWith('VU_'))return require('../extended/vu-symbols.cjs').resolve(im,s.name).offset
      throw Error('unbound '+s.name)
    }
    const c=o.code.find(x=>x.n===s.n),r=o.ro.find(x=>x.n===s.n);assert(c||r,'odd section');return (c?parseInt(c.id,16):r.at)+s.addr
  }
  const link=t=>{
    const d=Buffer.from(t.data),hi=[]
    for(const r of o.sections.filter(s=>s.type===9&&s.info===t.n&&s.size))for(let k=0;k<r.size;k+=8){
      const at=r.data.readUInt32LE(k),info=r.data.readUInt32LE(k+4),kind=info&255,w=d.readUInt32LE(at),S=place(o.symbols[info>>>8],kind,{id:t.id},w)
      if(kind===2)d.writeUInt32LE((w+S)>>>0,at)
      else if(kind===4)d.writeUInt32LE(((w&0xfc000000)|((((w&0x3ffffff)*4+S)>>>2)&0x3ffffff))>>>0,at)
      else if(kind===5)hi.push([at,w,S])
      else{assert.equal(kind,6);const low=(w<<16)>>16;for(const [a,hw,HS] of hi.splice(0)){const v=(((hw&0xffff)<<16)+low+HS)>>>0;d.writeUInt32LE(((hw&0xffff0000)|(((v+0x8000)>>>16)&0xffff))>>>0,a)}
        d.writeUInt32LE(((w&0xffff0000)|((S+low)&0xffff))>>>0,at)}
    }
    assert(!hi.length,'Unpaired address');return d
  }
  for(const c of o.code){let e=null;try{const d=link(c),a=parseInt(c.id,16);take(a,d,false);const ref=fromImage(im,a,d.length)
      // SHOW=address writes both versions of one function for a disassembler.
      if(process.env.SHOW===c.id)for(const [n,x] of [['new',d],['original',fromImage(im,a,fnRecord(program,c.id)?.bytes??d.length)]])fs.writeFileSync(path.join(process.env.SHOW_DIR||dir,n+'.bin'),x)
      const f=fnRecord(program,c.id);if(f&&f.bytes!==d.length&&!f.sections?.some(x=>x.id===c.id)&&f.span!==d.length&&!wholeTail(im,c.id,d.length,o,source))e=`${d.length} bytes, original ${f.bytes}`
      else if(!d.equals(ref)){let n=0;for(let i=0;i<d.length;i+=4)if(d.readUInt32LE(i)!==ref.readUInt32LE(i))n++;e=n+' words differ'}
    }catch(x){e=x.message.split('\n')[0]}
    result.set(c.id,e)}
  let tables=tableError;if(!tables)for(const r of o.ro){const d=link(r);if(r.at)take(r.at,d,true);if(!r.at||!d.equals(fromImage(im,r.at,d.length))){tables='table at '+hex(r.at)+' differs';break}}
  return {functions:result,tables}
}
// Which source files mention a function, apart from its own.
let refs
function users(program,id){
  if(!refs){refs=new Map();const walk=d=>{for(const e of fs.readdirSync(d,{withFileTypes:true})){const p=path.join(d,e.name);if(e.isDirectory()){if(e.name!=='include')walk(p)}else if(/\.(c|s)$/.test(e.name)){const own=e.name.replace(/\.\w+$/,'');for(const m of new Set(fs.readFileSync(p,'utf8').match(/\b(?:FUN|D|DAT|OVL)_[0-9a-f]{8}\b/g)||[])){const t=m.slice(-8);if(t!==own){if(!refs.has(t))refs.set(t,new Set());refs.get(t).add((d.includes('stages')?path.basename(d)+' ':'')+own)}}}}};walk(src)}
  return refs.get(id)||new Set()
}
module.exports={users,load,respell,join,compile,compare,done,image,fnRecord,root,src,split,mask,norm}
