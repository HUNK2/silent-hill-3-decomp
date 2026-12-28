# Silent Hill 3 (PS2, USA) source

Source for every tracked function in the main program, `SLUS_206.22`, and the 39 stage files. Each one compiles or assembles to the original game's exact bytes.

| Folder | Contents |
|---|---|
| `game` | The game's own code in the main program, one folder per system |
| `stages` | Code from the stage files, one source file per stage |
| `cri-middleware` | CRI's library code, which includes ADX audio, one file per function |
| `ps2-libraries` | PS2 system and standard C library code, one file per function |
| `ps2-kernel` | Small routines for the PS2 kernel |
| `assembly/handwritten` | Functions probably written in assembly originally |
| `assembly/compiled` | Compiled functions with no matching C yet, kept as assembly |
| `include` | Shared types, and in `ps2-helpers` the PS2 hardware operations that the C calls by name, such as `sh3_fpu_max` |
| `include/game`, `include/stages` | One header for each source file in `game` and `stages`, at the same path. It declares the functions of that file, and the other files include it |

`game/separate` and `stages/separate` hold a few functions that match only as files of their own.

## Names

- `functions.csv` lists every function with its name, address, size, file, compiler and options.
- **Almost all names are ours, not Konami's.** The game does not contain its function names. They describe what the code does.
- `name confidence` says how sure a name is. `high`: the game itself shows it, or it is a known library function. `medium`: the code clearly does this, but the wording is ours. `low`: part of it is assumed.
- A label such as `FUN_001f3050` is a function without a name, and `D_01d31654` is data without one. About ten library files keep all their labels, because they use a function's name for something else.
- Files with one function are on record with address labels. The build turns their names back into addresses, checks that the text is the recorded one, and compiles that.
- `data.csv` lists the named data with its address, kind and size. `part of` gives the bigger object that a value lies in, as address and offset. These names are ours too, except the ones marked `high`.
- Field names inside structs are ours too. A field whose meaning or object is not known keeps a placeholder such as `f1c0`, after its offset.
- A name ending in `_alt` is the same address as the name without it. The file uses that memory with two different types, and the original bytes only come out if both are described.
- Which functions shared a source file, and the file names, are partly guesses. Some file names come from the game.
- Type and field names are placeholders or guesses.

## Building

`node sh3/build.cjs`, run from the project's top folder, builds the main program and all stage files into `build` and compares them with the original. It takes three to four minutes, mostly because one library compiler runs in an emulator.

- All source comes from this folder. The compilers and their settings come from `sh3`.
- Functions and the constant tables that the C produces are built. Everything else is copied from the original game files: data, graphics chip programs, headers and padding. `build/report.json` counts both.
- Because of that, a function must keep its size and address here. To change the game, leave this folder as it is and make a mod: see `mods/README.md`.
- Library and assembly files must be the verified ones, so an edited one is refused.
- Check the files with many functions against the original: `node sh3/organise/check.cjs --tree src`. Add file names to check only those.
- Compiler for the game and stages: Metrowerks C for PS2 3.0.3, options `-O3,p -sdatathreshold 0`.
- This compiler orders some constants differently from run to run, depending on the size of its environment. `sh3/organise/check.cjs` sets a fixed one, with other sizes for the files in `environment.json`. Even so, a few files miss now and then on a busy computer. The checker then compiles the file again, up to five times, and says so.
- Some functions are missing from their header, which then lists them in a comment. They use a type that only their own file describes, or another file describes them differently and the bytes need it that way. Files that use them declare them themselves. A few files leave out a whole header for the same reason.
- `SH3_RODATA` and `SH3_TAIL_ENTRY` comments are read by the checker.
- Game data, graphics chip programs and the sound and input processor's code are not included.

[sh3/README.md](../sh3/README.md) says how to change the source and the names.
