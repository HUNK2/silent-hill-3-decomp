# Compilers

These programs are not included. Put them in this folder under these names, then run `node sh3/setup.cjs`. It checks each file, because another version gives other bytes.

| File in `sh3/tools` | What it is |
|---|---|
| `mwcc/mwccps2.exe`, `mwcc/LMGR326B.dll` | Metrowerks C for PS2 3.0.3, build 020716. It compiled the game's own code |
| `rust-lld.exe` | The linker that comes with Rust 1.98.1 for Windows |
| `ee-gcc/cc1-2.9.exe` | GNU C 2.9-ee-991111b, for some library code |
| `ee-gcc/ee-as.exe` | The assembler that goes with it |
| `ee-gcc/linux/cc1`, `ee-gcc/linux/ee-as` | GNU C 2.96-ee-001003-1 and its assembler, for most library code. They are Linux programs |
| the rest of `ee-gcc/linux` | A small Linux that runs inside Node.js, only to run those two |

## Where to get them

- **Metrowerks C** is an old commercial compiler. This project cannot offer it.
- **`rust-lld.exe`**: run `rustup toolchain install 1.98.1`, then copy `lib/rustlib/x86_64-pc-windows-msvc/bin/rust-lld.exe` from that toolchain's folder.
- **`cc1-2.9.exe`** and **`ee-as.exe`**: [this folder](https://github.com/AngheloAlf/sce_ps2_sdk_24/tree/5c8bdf31f6bdd82ba4456413594198b5bd469f43/local/sce/ee/gcc), as `lib/gcc-lib/ee/2.9-ee-991111/cc1.exe` and `bin/ee-as.exe`.
- **`linux/cc1`** and **`linux/ee-as`**: [ee-gcc2.96.tar.xz](https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.96.tar.xz), as `lib/gcc-lib/ee/2.96-ee-001003-1/cc1` and `bin/ee-as`.
- **`linux/libv86.mjs`** and **`linux/v86.wasm`**: [v86 0.5.494](https://www.npmjs.com/package/v86/v/0.5.494).
- **`linux/seabios.bin`** and **`linux/vgabios.bin`**: [the v86 project](https://github.com/copy/v86/tree/master/bios).
- **`linux/bzimage`**: [buildroot-bzimage68.bin](https://i.copy.sh/buildroot-bzimage68.bin), renamed.
- **`linux/ld-linux.so.2`** and **`linux/libc.so.6`**: from Debian's [libc6 2.36-9+deb12u14 for i386](https://deb.debian.org/debian/pool/main/g/glibc/libc6_2.36-9+deb12u14_i386.deb).

To keep the disc image, Metrowerks C or the linker somewhere else, set `SH3_ISO`, `SH3_MWCC` or `SH3_LLD` to the file.
