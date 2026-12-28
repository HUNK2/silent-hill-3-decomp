// Cygnus 2.96 is an i386 Linux toolchain. Run the pinned build in a small
// in-memory machine. No host directories, game data or network are mounted.
const {Worker,isMainThread,parentPort}=require('node:worker_threads')
const fs=require('node:fs')
const path=require('node:path')
const {pathToFileURL}=require('node:url')
const assert=require('node:assert/strict')
const sha=b=>require('node:crypto').createHash('sha256').update(b).digest('hex')
const root=path.resolve(__dirname,'../tools/ee-gcc/linux')
const files={
  'libv86.mjs':'65891be1bf55be4f6d77e29e0aedd3c661c723916063620b14432d321cbba1c9',
  'v86.wasm':'89743e8a7cceb91f8a702b0bd84b975711e7feacff7803f577cde3cb4087502a',
  'seabios.bin':'73e3f359102e3a9982c35fce98eb7cd08f18303ac7f1ba6ebfbe6cdc1c244d98',
  'vgabios.bin':'a4bc0d80cc3ca028c73dafa8fee396b8d054ce87ebd8abfbd31b06b437607880',
  bzimage:'507a759c70ab7a490a233be454d0b5b88bc667956a410b531cb4edc091e2eb1c',
  'ld-linux.so.2':'8b8fc0e5299310235f0238db8d1bfeeafed24bb68201879e6dbc2fe0576eb593',
  'libc.so.6':'ef7792b351dba25b48ad223224966db839b132efd7755d26f422ba2eb0f1a6a1',
  cc1:'59ec92b3f9f3513e0633331af304733e3094de30884e662a8cb584a51c1c42b5',
  'ee-as':'b8cfdb6ecb6931642914020f92a62e653378f57230eed4895f69afa050d47b5e'
}
const runtime=sha(JSON.stringify(files))
function pinned(name){
  const b=fs.readFileSync(path.join(root,name))
  assert.equal(sha(b),files[name],'Unexpected Linux tool file '+name)
  return b
}
async function boot(){
  pinned('libv86.mjs')
  const {V86}=await import(pathToFileURL(path.join(root,'libv86.mjs')).href)
  const image=name=>({buffer:Uint8Array.from(pinned(name)).buffer})
  const vm=new V86({
    wasm_fn:async imports=>(await WebAssembly.instantiate(pinned('v86.wasm'),imports)).instance.exports,
    bios:image('seabios.bin'),vga_bios:image('vgabios.bin'),bzimage:image('bzimage'),
    memory_size:96*1024*1024,cmdline:'console=ttyS0,115200 loglevel=3 quiet',
    autostart:true,filesystem:{},disable_mouse:true,disable_keyboard:true,disable_speaker:true
  })
  let log='',serial=0
  vm.add_listener('serial0-output-byte',c=>{log=(log+String.fromCharCode(c)).slice(-16384)})
  async function wait(pattern){
    const end=Date.now()+35000
    while(!pattern.test(log)){
      if(Date.now()>end)throw Error('EE GCC guest timeout. '+log.slice(-600))
      await new Promise(resolve=>setTimeout(resolve,10))
    }
    const output=log
    log=''
    return output
  }
  await wait(/~% /)
  for(const f of ['cc1','ee-as','ld-linux.so.2','libc.so.6'])await vm.create_file('/'+f,pinned(f))
  vm.serial0_send('stty -echo; cd /tmp; cp /mnt/cc1 /mnt/ee-as /mnt/ld-linux.so.2 /mnt/libc.so.6 . && chmod +x cc1 ee-as ld-linux.so.2; echo SETUP-$?-OK\n')
  await wait(/SETUP-0-OK/)
  return async(source,level,asDebug,sections,assembly)=>{
    assert(['-O0','-O1','-O2','-O3'].includes(level))
    assert.equal(typeof asDebug,'boolean')
    assert.equal(typeof sections,'boolean')
    if(!vm.is_running())await vm.run()
    const name='c'+(++serial)
    await vm.create_file('/'+name+(assembly?'.s':'.c'),source)
    const launch='./ld-linux.so.2 --library-path /tmp /tmp/'
    // The assembly input is the output of the pinned GCC 2.9, never user text.
    if(assembly)vm.serial0_send(launch+'ee-as -G0 -EL -o /mnt/'+name+'.o /mnt/'+name+'.s; echo STATUS-$?-END\n')
    else vm.serial0_send(launch+'cc1 -quiet '+level+' -G0 '+(sections?'-ffunction-sections ':'')+'/mnt/'+name+'.c -o candidate.s && '+
      launch+'ee-as -G0 -EL '+(asDebug?'-g -gstabs ':'')+'-o /mnt/'+name+'.o candidate.s; echo STATUS-$?-END\n')
    const out=await wait(/STATUS-\d+-END/)
    await vm.stop()
    assert(out.includes('STATUS-0-END'),out.slice(-1800))
    return vm.read_file('/'+name+'.o')
  }
}

// The existing compiler loop is synchronous. Only its small guest talks
// over the worker channel. Run one compilation per message, in order.
if(!isMainThread&&require('node:worker_threads').workerData==='ee296'){
  let compile
  parentPort.on('message',async({source,level,asDebug,sections,assembly,buffer})=>{
    const state=new Int32Array(buffer,0,2),output=new Uint8Array(buffer,8)
    try{
      compile??=await boot()
      const object=await compile(source,level,asDebug,sections,assembly)
      assert(object.length>0&&object.length<=output.length)
      output.set(object)
      state[1]=object.length
    }catch(e){
      const message=Buffer.from(e.message).subarray(0,4096)
      output.set(message)
      state[1]=-message.length
    }
    Atomics.store(state,0,1)
    Atomics.notify(state,0)
  })
}
let worker
function assemble(source,level,asDebug=false,sections=false,assembly=false){
  if(!worker){
    worker=new Worker(__filename,{workerData:'ee296'})
    worker.unref()
  }
  const buffer=new SharedArrayBuffer(1024*1024+8),state=new Int32Array(buffer,0,2)
  worker.postMessage({source,level,asDebug,sections,assembly,buffer})
  if(Atomics.wait(state,0,0,90000)==='timed-out'){
    worker.terminate()
    worker=null
    throw Error('No response from the EE GCC compiler')
  }
  const size=state[1]
  if(size<=0)throw Error(Buffer.from(buffer,8,-size).toString())
  return Buffer.from(new Uint8Array(buffer,8,size))
}
// Assemble the text that the pinned Windows GCC 2.9 wrote. LF line endings only.
const assembleText=text=>assemble(Buffer.from(text.toString('latin1').replace(/\r/g,''),'latin1'),'-O2',false,false,true)
module.exports={assemble,assembleText,compiler:files.cc1,assembler:files['ee-as'],runtime,files}
