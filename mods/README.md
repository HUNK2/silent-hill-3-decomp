# Mods

Each folder here is one mod. It holds only the files that differ from `src`, at the same place. `src` itself stays the exact original and is never edited for a mod.

## Make one

Run the full build once first: `node sh3/build.cjs`.

1. Copy the file you want to change, for example `src/game/save/save_menu.c` to `mods/my-mod/game/save/save_menu.c`.
2. Edit the copy.
3. From the project's top folder, run `powershell -ExecutionPolicy Bypass -File sh3/play.ps1 my-mod`. It builds the mod, puts it on a copy of the disc and starts the game.

To build without playing, run `node sh3/mod.cjs my-mod`. The game files go to `build/mods/my-mod`, with a `report.json` that lists every changed function. `--disc` also writes `build/disc/game.iso`. Running `play.ps1` without a name plays the exact build.

## What can change

| Change | What happens |
|---|---|
| A function that still fits | It stays where it was |
| A longer function | It moves to spare memory, and the old place jumps to it |
| New functions, text, constants, variables | They go to spare memory |
| A new `.c` file, such as `game/new/name.c` | Its functions can be called from any changed file |
| A header in `include` | Every file that uses it is compiled again |
| A stage file | Same as the main program |

- Spare memory is 148 KB, `0x01f7ae00` to `0x01fa0000`. The game's own debug report calls it the free segment.
- **Not possible yet:** files in the library and `assembly` folders, single-function files with an address as their name, files in `separate`, and data that is still only in the original game file.
- Keep the `SH3_RODATA` comments. They say where the original constants are.
- The game gets a new checksum, so the emulator does not apply settings, patches or save states made for the original.

## Examples

| Mod | Shows |
|---|---|
| `red-highlight` | A small edit that fits: the box behind yes/no answers is red |
| `rainbow-highlight` | A new function in its own file: the box on the save screen changes colour all the time |

Both are visible in the first memory card question after starting the game with an empty memory card.

## The test emulator

`play.ps1` uses its own copy of PCSX2, which you set up once. Copy the program's folder to `build/emulator`, add an empty file named `portable.ini` there, start it and choose your BIOS. The file keeps it apart from your normal PCSX2, with its own settings and memory cards. You can also open `build/disc/game.iso` in any other PS2 emulator.

`python sh3/emulator.py` reads and writes the running game's memory, presses buttons and takes pictures. It needs PINE turned on in that emulator's advanced settings, with port 28311, and these keys for the first controller: arrows, K cross, L circle, J square, I triangle, Enter start, Backspace select, Q and E for L1 and R1, 1 and 3 for L2 and R2.

 `node sh3/mod-check.cjs` checks the mod builder: all of `src`, unedited, must come out unchanged.
