# Building the game

You need Windows, [Node.js](https://nodejs.org) 24, your own image of the US disc (`SLUS-20622`), and the old compilers.

1. Download this project: **Code**, then **Download ZIP**, or use `git clone`.
2. Put your disc image at `original/game.iso` inside the project's folder.
3. Get the compilers. [This list](../sh3/tools/README.md) has each file and where it goes. It is the hardest step, and one of them is an old commercial program that cannot be offered here.
4. Open a terminal in the project's folder and check that everything is in place:
   ```
   node sh3/setup.cjs
   ```
   It names anything that is missing.
5. Build. It takes about four minutes:
   ```
   node sh3/build.cjs
   ```

It ends with `OK: all 40 game files are identical to the original`. The files are in `build`.

To put them on a copy of your disc, run `node sh3/disc.cjs`. It writes `build/disc/game.iso`, which a PS2 emulator can open. Your own image is not changed.

Next: [make a mod](../mods/README.md), or read [how the source is laid out](../src/README.md).
