// The names in the source and the addresses they stand for.
const fs=require('fs'),path=require('path')
const name=new Map(),label=new Map()  // "address" or "stage:address" -> name, name -> FUN_address
for(const f of ['high','medium','low'])for(const l of fs.readFileSync(path.join(__dirname,f+'.tsv'),'utf8').trim().split(/\r?\n/).slice(1)){
  const [a,n]=l.split('\t');if(label.has(n))throw Error('Two functions are called '+n);name.set(a,n);label.set(n,'FUN_'+a.slice(-8))}
// The same for the game's data, from sh3/data-names. NAME_alt is the same address
// again in a file that also describes it with another type.
const data=new Map(),dataLabel=new Map()
for(const l of fs.readFileSync(path.join(__dirname,'../data-names/apply-labels.tsv'),'utf8').trim().split(/\r?\n/).slice(1)){
  const [program,address,,n]=l.split('\t'),a=address.slice(2).toLowerCase();if(dataLabel.has(n))throw Error('Two data labels are called '+n)
  data.set(program==='main'?a:program+':'+a,n);dataLabel.set(n,'D_'+a)
  // A callback has its function's own name, and that name already has its address.
  if(label.has(n)&&label.get(n)!=='FUN_'+a)throw Error('A function and data are both called '+n)
}
for(const [n,x] of [...dataLabel]){const alt=n+'_alt';if(label.has(alt)||dataLabel.has(alt))throw Error('Taken: '+alt);dataLabel.set(alt,x)}
const labelOf=n=>label.get(n)||dataLabel.get(n)
const dataName=(x,stage)=>{const m=/^(?:D|DAT)_([0-9a-fA-F]{8})$/.exec(x);if(!m)return;const a=m[1].toLowerCase();return stage&&data.get(stage+':'+a)||data.get(a)}
// Name for a label such as FUN_0019A910, as used in one source file.
function nameOf(x,stage){
  const m=/^(FUN|OVL)_([0-9a-fA-F]{8})$/.exec(x);if(!m)return
  const a=m[2].toLowerCase();return stage&&name.get(stage+':'+a)||(m[1]==='FUN'?name.get(a):undefined)
}
// The checker finds functions by address. Give the named symbols of a compiled
// object their address labels in a new string table; nothing else changes.
function toAddresses(object){
  const b=Buffer.from(object),u=i=>b.readUInt32LE(i),n=b.readUInt16LE(48),at=k=>u(32)+40*k
  for(let k=0;k<n;k++)if(u(at(k)+4)===2){
    const s=at(k),t=at(u(s+24)),old=b.subarray(u(t+16),u(t+16)+u(t+20)),extra=[];let size=old.length
    for(let i=u(s+16);i<u(s+16)+u(s+20);i+=16){const p=u(i),x=labelOf(old.toString('latin1',p,old.indexOf(0,p)));if(x){b.writeUInt32LE(size,i);extra.push(Buffer.from(x+'\0'));size+=x.length+1}}
    if(!extra.length)return b
    b.writeUInt32LE(b.length,t+16);b.writeUInt32LE(size,t+20);return Buffer.concat([b,old,...extra])
  }
  return b
}
// The same source with address labels, for the checker's own text searches.
const plain=text=>text.replace(/\b[a-zA-Z_]\w*\b/g,x=>labelOf(x)||x)
// The files with one function each. Their exact text is on record, so a name goes in
// only if the text comes back unchanged when the names are turned into addresses again.
const code=(text,change)=>text.replace(/\/\*[^]*?\*\/|\/\/[^\n]*|"(?:[^"\\\n]|\\.)*"|\b[A-Za-z_]\w*\b/g,(x,at)=>/^\w/.test(x)?change(x,/^\s*\(/.test(text.slice(at+x.length,at+x.length+9))):x)
// A plain word such as read or write is also a common field name. It is the function only before a bracket.
const word=n=>/^[a-z0-9]+$/.test(n)
const toLabels=text=>code(text,(x,call)=>!word(x)||call?labelOf(x)||x:x)
function toNames(text,stage){
  const named=code(text,(x,call)=>/^FUN_[0-9a-f]{8}$/.test(x)?(n=>n&&(!word(n)||call)?n:x)(nameOf(x,stage)):/^D_[0-9a-f]{8}$/.test(x)?dataName(x,stage)||x:x)
  return toLabels(named)===text?named:text
}
module.exports={toLabels,toNames,name,label,nameOf,data,dataLabel,dataName,toAddresses,plain}
