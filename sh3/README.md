# Build tools and records

Run every command from the project's top folder.

| Command | What it does |
|---|---|
| `node sh3/setup.cjs` | Checks that your disc image and the compilers are the right ones |
| `node sh3/build.cjs` | Builds the whole game from `src` into `build` and compares all 40 files with the original |
| `node sh3/organise/check.cjs --tree src [file ...]` | Checks single source files, for example `game/save/save_menu.c` |
| `node sh3/mod.cjs NAME` | Builds the mod in `mods/NAME` |
| `node sh3/mod-check.cjs` | Checks the mod builder: all of `src`, unedited, must come out unchanged |
| `powershell -ExecutionPolicy Bypass -File sh3/play.ps1 [NAME]` | Puts the game or a mod on a copy of the disc and starts it |

## Changing the source

1. Edit a file in `src/game` or `src/stages`.
2. Run `check.cjs` on it. Every function in the file must still be exact.
3. Run the full build before you share the change.

Functions in the library folders are checked against a recorded text, so an edited one is refused. Function names come from `names/*.tsv` and data names from `data-names/apply-labels.tsv`. A new name must go there and in every file that uses it.

## What counts as a match

- Every byte of the function is the same as on the disc, with the original compiler.
- C files have no assembly and no raw bytes. PS2 instructions that C cannot express go through the shared headers in `src/include/ps2-helpers`.
- Assembly has real instructions and labels. One function loads a 16-byte constant, which is written as data.

## Folders

| Folder or file | Contents |
|---|---|
| `paths.cjs` | Where your disc image and the compilers are |
| `extended` | The compilers' settings, the linkers and the comparison. `work` has a record for each match |
| `full`, `work` | The same for functions that were matched first |
| `assembly` | The functions kept as assembly, and their checker |
| `organise` | Checks files with many functions |
| `runs`, `../ps2-baseline` | The address and size of every function |

The names of the workers in the records, such as `sol-03`, are AI models' work queues.
