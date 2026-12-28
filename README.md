<p align="center"><img src="docs/banner.gif" alt="Silent Hill 3 Decompilation Project" width="100%"></p>

<p align="center">
<b>The code of Silent Hill 3 on PlayStation 2, rebuilt so that people can read it, study it and change it.</b><br>
<a href="#questions">Questions</a> · <a href="docs/BUILDING.md">Build it</a> · <a href="mods/README.md">Make a mod</a> · <a href="src/README.md">Read the code</a>
</p>

## What is this?

A game disc holds code that only the console can read. This project turned it back into code that a person can read, a process called decompilation.

To prove that nothing was changed or guessed wrong, the new code is built into a game again and compared with the original. Every byte is the same.

<img src="docs/how-it-works.svg" alt="The game disc, then this project's readable code, then a rebuilt game that is identical to the original" width="100%">

## How far is it?

<img src="docs/progress.svg" alt="100% of the main game code is rebuilt: 9,824 functions, 97.3% as C code and 2.7% as assembly" width="100%">

A function is one small piece of code with one job, such as opening a door or fading the light of a gunshot. The game's main program and all 39 of its stage files are covered.

There is still work left: better names, and parts that are hard to read.

## What does it look like?

The game does not say what its functions are called, so each one starts as a number. We worked out what they do and named them.

<img src="docs/before-after.svg" alt="The same function before, named FUN_001a8fc0, and after, named player_weapon_fade_muzzle_flash" width="100%">

## What can you do with it?

- **Find out how the game works**, from enemies to fog to how much damage a hit does.
- **Make mods.** You can change the code itself, and add new code. Two small examples are included:

<img src="docs/mods.svg" alt="Drawing of a yes or no question: grey highlight in the original, red in one mod, changing colours in the other" width="100%">
<p align="center"><sub>A drawing, not a screenshot.</sub></p>

## Questions

**Can I download and play the game here?**<br>
No. The game is not included. You need your own copy.

**Is this a PC version or a remaster?**<br>
No. It builds the same PlayStation 2 game. Code like this can help people who want to make such things, but that is a separate and very large job.

**Do I need to know how to code?**<br>
Not to look around. Building it needs some patience and old tools, and mods need some C.

**Are these Konami's own names and comments?**<br>
No. Almost all names are ours, and some will be wrong. The [function list](src/functions.csv) says how sure each one is.

**Who wrote it?**<br>
AI models did most of the matching and naming, directed by a person. A checker only accepted code that gives exactly the original bytes. It cannot check names, so those can be wrong.

**Is everything in here?**<br>
The main game code is. Pictures, sound, models, text and some special graphics and sound chip code are not. The build takes what it needs from your own disc.

## Build it yourself

You need Windows, your own US disc image, and some old compilers. The [building guide](docs/BUILDING.md) goes step by step.

<details>
<summary><b>For developers: numbers and folders</b></summary>

| | Functions | Bytes | Share of the code |
|---|---:|---:|---:|
| Matching C | 9,617 | 2,424,732 | 97.3% |
| Handwritten assembly, kept as assembly | 89 | 20,300 | 0.8% |
| Compiled code with no matching C yet, kept as assembly | 118 | 47,172 | 1.9% |
| **Total** | **9,824** | **2,492,204** | **100%** |

A full build compares all 40 game files with the originals. About a quarter of their bytes is data and graphics chip programs, which the build copies from your disc.

| Folder | Contents |
|---|---|
| [src](src/README.md) | The source |
| [mods](mods/README.md) | How to change the game, and examples |
| [sh3](sh3/README.md) | The build tools, the checkers and the record of each match |

</details>

## Rights

This is a fan project. It is not made or approved by Konami, who own Silent Hill 3 and its characters. There are no game files, compilers or listings of the original code here. The source was reconstructed from the game, so no licence is offered for it.
