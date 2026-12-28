<p align="center"><img src="docs/banner.gif" alt="Silent Hill 3 Decompilation Project" width="100%"></p>

# Silent Hill 3 decompilation

This is the code of **Silent Hill 3** (PlayStation 2, USA, `SLUS-20622`), turned back into source that people can read and change. It builds to the original game's exact bytes, for the main program and all 39 stage files.

**The game is not included.** You need your own copy to build anything.

## Progress

| | Functions | Bytes | Share of the code |
|---|---:|---:|---:|
| Matching C | 9,617 | 2,424,732 | 97.3% |
| Handwritten assembly, kept as assembly | 89 | 20,300 | 0.8% |
| Compiled code with no matching C yet, kept as assembly | 118 | 47,172 | 1.9% |
| **Total** | **9,824** | **2,492,204** | **100%** |

"Matching" means that the original compiler turns this source into the same bytes that are on the disc.

There is still work left: better names, and parts that are hard to read.

## Example

This fades out the flash of a gunshot:

```c
void player_weapon_fade_muzzle_flash(void) {
    player_weapon_muzzle_flash -= 0.2f * (float)frame_get_step();
    player_weapon_muzzle_flash = (player_weapon_muzzle_flash > 0.0f) ? player_weapon_muzzle_flash : 0.0f;
}
```

## Building

You need Windows, [Node.js](https://nodejs.org) 24, your own US disc image, and some old compilers. The [building guide](docs/BUILDING.md) goes step by step.

## Mods

You can change the code and add new code. The [mod guide](mods/README.md) explains how, with two small examples.

## Questions

**Can I download and play the game here?**<br>
No. This is only the code. You need your own copy of the game.

**Is this a PC version or a remaster?**<br>
No. It builds the same PlayStation 2 game. A PC version would be a separate and very large job.

**Are the names Konami's?**<br>
Almost all of them are ours, and some will be wrong. The [function list](src/functions.csv) says how sure each one is.

**Who wrote it?**<br>
AI models did most of the matching and naming, directed by a person. A checker only accepted code that gives exactly the original bytes. It cannot check names or comments.

**Is everything in here?**<br>
The main game code is. Pictures, sound, models, text and some graphics and sound chip code are not. The build takes what it needs from your own disc.

## Folders

| Folder | Contents |
|---|---|
| [src](src/README.md) | The source |
| [mods](mods/README.md) | How to change the game, and examples |
| [sh3](sh3/README.md) | The build tools, the checkers and the record of each match |

## Licence

Our own work here, such as the build tools, names, comments and guides, is under the [MIT licence](LICENSE).

It cannot cover what is not ours. Silent Hill 3, its characters and its original code belong to Konami, and the library parts belong to their owners, such as Sony and CRI. The source was reconstructed from the game, so the licence gives you no rights to the game itself.

This is a fan project. It is not made or approved by Konami. There are no game files, compilers or listings of the original code here.

## Credits

- **Team Silent and Konami**, who made Silent Hill 3.
- [**Memory of Alessa**](https://github.com/dreamingmoths/memory-of-alessa) by dreamingmoths and contributors, a separate, human-made decompilation of Silent Hill 3. The compiler settings used here started from theirs. They are not part of this project and [do not support AI-driven work](https://github.com/dreamingmoths/memory-of-alessa/blob/HEAD/docs/llm-policy.md), so please do not take questions about this one to them.
- [Ghidra](https://github.com/NationalSecurityAgency/ghidra) and the [Emotion Engine extension](https://github.com/chaoticgd/ghidra-emotionengine-reloaded) by chaoticgd, used to read the original code.
- [m2c](https://github.com/matt-kempster/m2c) by Matt Kempster and contributors, used for some first drafts.
- [decomp.me's compiler collection](https://github.com/decompme/compilers) and [AngheloAlf's PS2 toolchain archive](https://github.com/AngheloAlf/sce_ps2_sdk_24), for keeping the old GNU compilers available.
- [v86](https://github.com/copy/v86) by copy, which runs the old Linux compiler on Windows.
- [PS2SDK](https://github.com/ps2dev/ps2sdk) by ps2dev, for its PS2 system call documentation.
