// Where the files are that this project cannot include. Put them in these places,
// or name another place with the environment variable. node sh3/setup.cjs checks them.
const path=require('node:path'),root=path.join(__dirname,'..')
require('node:fs').mkdirSync(path.join(__dirname,'tmp'),{recursive:true}) // working files
module.exports={
  root,
  // Your own image of the US disc, SLUS-20622
  iso:process.env.SH3_ISO||path.join(root,'original/game.iso'),
  // Metrowerks C for PS2 3.0.3, with LMGR326B.dll next to it
  mwcc:process.env.SH3_MWCC||path.join(root,'sh3/tools/mwcc/mwccps2.exe'),
  // The linker that comes with Rust 1.98.1 for Windows
  lld:process.env.SH3_LLD||path.join(root,'sh3/tools/rust-lld.exe'),
  // The GNU compilers for the PS2 libraries
  gcc:path.join(root,'sh3/tools/ee-gcc')
}
