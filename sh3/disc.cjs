// Puts built game files into a copy of the disc image. The original image is
// only read. The copy is made once and reused: every run writes all game files
// again, so nothing is left from an earlier build.
//
// usage: node sh3/disc.cjs [--from build] [--out build/disc/game.iso]
// sh3/paths.cjs says where the original image is.
const fs=require('fs'),path=require('path'),assert=require('assert/strict'),{sha}=require('./extended/inventory.cjs')
const root=path.join(__dirname,'..'),SECTOR=2048
const ISO=require('./paths.cjs').iso
const PROGRAM='SLUS_206.22',ARCHIVE='B0.MFA'
const ORIGINAL={[PROGRAM]:'49b29e7a74522cc86e9ec442416e438ec013533472245fec3b01fbe622497809',[ARCHIVE]:'6bca91716c886c62ba1617106a03536d1a2cab8fdd54a68cecc6f31bfb1793e3'}
const read=(fd,at,n)=>{const b=Buffer.alloc(n);assert.equal(fs.readSync(fd,b,0,n,at),n);return b}
// Where a file in the top folder is: its directory entry, first sector and size.
function find(fd,name){
  const v=read(fd,16*SECTOR,SECTOR),at=v.readUInt32LE(158)*SECTOR,d=read(fd,at,v.readUInt32LE(166))
  for(let i=0;i<d.length;){if(!d[i]){i=(Math.floor(i/SECTOR)+1)*SECTOR;continue}
    if(d.toString('latin1',i+33,i+33+d[i+32]).split(';')[0]===name)return {entry:at+i,sector:d.readUInt32LE(i+2),size:d.readUInt32LE(i+10)}
    i+=d[i]}
  assert.fail(name+' is not on the disc')
}
// Where each stage file lies inside the archive.
function stages(b){
  const start=b.length-b.readUInt32LE(0xdc),out=new Map()
  for(let i=0;i<b.readUInt32LE(0xd8);i++){const p=0xe0+16*i,s=b.readUInt32LE(p);out.set(b.toString('ascii',s,b.indexOf(0,s)),{at:start+b.readUInt32LE(p+4),size:b.readUInt32LE(p+12)})}
  return out
}
function write(from,out){
  assert.notEqual(path.resolve(out).toLowerCase(),path.resolve(ISO).toLowerCase(),'That is the original image')
  const src=fs.openSync(ISO,'r'),length=fs.fstatSync(src).size
  const was={};for(const n of [PROGRAM,ARCHIVE]){const f=find(src,n);was[n]={...f,data:read(src,f.sector*SECTOR,f.size)};assert.equal(sha(was[n].data),ORIGINAL[n],'Not the expected US disc: '+n)}
  fs.mkdirSync(path.dirname(out),{recursive:true})
  if(!fs.existsSync(out)||fs.statSync(out).size<length){console.log('Copying the disc image once...');fs.copyFileSync(ISO,out)}
  const archive=Buffer.from(was[ARCHIVE].data);let changed=0
  for(const [name,s] of stages(archive)){const f=path.join(from,name);if(!fs.existsSync(f))continue
    const d=fs.readFileSync(f);assert.equal(d.length,s.size,'Stage files must keep their size: '+name);if(!d.equals(archive.subarray(s.at,s.at+s.size)))changed++;d.copy(archive,s.at)}
  const program=fs.readFileSync(path.join(from,PROGRAM)),fd=fs.openSync(out,'r+'),p=was[PROGRAM],a=was[ARCHIVE]
  if(!program.equals(p.data))changed++
  fs.writeSync(fd,archive,0,archive.length,a.sector*SECTOR)
  // A longer program goes behind the end of the disc, and its entry points there.
  const room=Math.ceil(p.size/SECTOR)*SECTOR,moved=program.length>room,sector=moved?Math.ceil(length/SECTOR):p.sector
  const padded=Buffer.alloc(Math.ceil(program.length/SECTOR)*SECTOR);program.copy(padded)
  fs.ftruncateSync(fd,moved?sector*SECTOR+padded.length:length)
  if(moved)fs.writeSync(fd,p.data,0,p.data.length,p.sector*SECTOR)
  fs.writeSync(fd,padded,0,padded.length,sector*SECTOR)
  const e=Buffer.alloc(16);e.writeUInt32LE(sector,0);e.writeUInt32BE(sector,4);e.writeUInt32LE(program.length,8);e.writeUInt32BE(program.length,12)
  fs.writeSync(fd,e,0,16,p.entry+2)
  // Read everything back.
  const now=find(fd,PROGRAM);assert(read(fd,now.sector*SECTOR,now.size).equals(program));assert(read(fd,a.sector*SECTOR,a.size).equals(archive))
  fs.closeSync(fd);fs.closeSync(src)
  return {changed,moved}
}
module.exports={write,ISO}
if(require.main===module){
  const arg=(n,d)=>{const i=process.argv.indexOf('--'+n);return path.resolve(i<0?path.join(root,d):process.argv[i+1])}
  const from=arg('from','build'),out=arg('out','build/disc/game.iso'),r=write(from,out)
  console.log(out);console.log(r.changed?r.changed+' game files differ from the original':'All game files equal the original')
}
