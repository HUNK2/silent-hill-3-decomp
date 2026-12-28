// Checks the files that you have to supply yourself.
// usage: node sh3/setup.cjs
const fs=require('node:fs'),path=require('node:path'),{createHash}=require('node:crypto'),paths=require('./paths.cjs')
const sha=b=>createHash('sha256').update(b).digest('hex'),bad=[]
if(process.platform!=='win32')bad.push('Windows is needed, because most of the compilers are Windows programs')
if(+process.versions.node.split('.')[0]<24)bad.push('Node.js 24 is needed. This is '+process.version)
function check(file,want){
  const name=path.relative(paths.root,file),b=fs.existsSync(file)&&fs.readFileSync(file)
  if(!b)bad.push('Missing: '+(name.startsWith('..')?file:name));else if(sha(b)!==want)bad.push('Another version: '+(name.startsWith('..')?file:name))
}
check(paths.mwcc,'c894c769efbce7938f7c334ee408e6e3c1fae2da033e02cbdecfe9f88210f236')
check(path.join(path.dirname(paths.mwcc),'LMGR326B.dll'),'cf78f32244ad6b5a716589403663030de9cb604f4027d0a3da92de2a91506d83')
check(paths.lld,'8df92c6060a3b001e57b63980b2a51c16f8e7113920af17df4a0053ce75a1cfd')
check(path.join(paths.gcc,'cc1-2.9.exe'),'124f7c6870b7facbaecbc51f0b87c0aad46db5f6ed491c21638e1da991e45be5')
check(path.join(paths.gcc,'ee-as.exe'),'5ae3c981bb4e105bd1edfc48c11f15a932dbbf4680be46edc46c55a869885f9e')
for(const [f,h] of Object.entries(require('./extended/ee-linux.cjs').files))check(path.join(paths.gcc,'linux',f),h)
if(!fs.existsSync(paths.iso))bad.push('Missing: '+paths.iso+' (your own image of the US disc, SLUS-20622)')
else try{require('./extended/inventory.cjs').catalog()}catch(e){bad.push('The disc image: '+e.message.split('\n')[0])}
if(bad.length){console.log(bad.join('\n')+'\n\nSee README.md and sh3/tools/README.md.');process.exit(1)}
console.log('Everything is in place. Next: node sh3/build.cjs')
