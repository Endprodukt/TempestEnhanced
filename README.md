# Tempest Enhanced

Atari's *Tempest* (1981) on a VectorPie cabinet's vector monitor, with a
widescreen layout and optional modern effects.

The game itself is the original: Atari's program runs unchanged from your
own ROM set on an emulated 6502, together with the cabinet's vector
generator, its two POKEY sound chips and its EAROM, all written in C and
checked frame by frame against MAME. Everything around the game is new:
the picture laid out for a horizontal 4:3 tube, smooth 50 Hz motion, the
effects below, a service menu, high scores kept for the VectorPie menu,
and the controls of the VectorPie cabinet.

## What you need

- A VectorPie cabinet (Raspberry Pi with a USB-DVG vector board) with the
  VectorPie menu 1.1.9 or newer.
- The Tempest ROMs. They are **not** included. The game looks for MAME's
  `tempest.zip` (revision 3) in `/persistent/games/tpenhanced/roms/`, in
  the ROM folders of the cabinet's `advmame.rc` (`dir_rom`) and in
  `/usr/local/share/advance/rom`. The older set in 2K chips that
  AdvanceMAME uses works too; the current MAME set is preferred, because
  its PROM `136002-125` gives the vector generator's exact timing.

### CAX 2026 and Tempest Tubes

- **Tempest CAX 2026** v1.2 (github.com/shupac800/tempest-cax-2026)
  is built in: purple levels after the greens up to level 112,
  seven-digit scores, start on any level, the level reached in the high
  score table. It needs no chips of its own. The game makes it at
  start-up from your revision 3 ROMs with David Shuman's changes, which
  are part of this project with his permission.
- **Tempest Tubes** is built in too: Duncan Brown's 16 other well
  shapes. It needs no chip of its own either. The game makes it from your
  revision 3 ROMs with the bytes Tubes changed, which are part of this
  project with permission.

## Installing

Put `tpenhanced-<version>.vpk` in the `games/` folder of a USB drive (or
copy it to `/persistent/games/packages/`), then choose **Settings → GAMES →
INSTALL GAMES** in the VectorPie menu. The game is listed under Atari.

## Playing

The cabinet's spinner, fire and superzapper buttons, START and COIN work
as on the original. Hold **START 1 and FIRE** together (or press the
service key, F2 on a keyboard) to open the service menu:

- **Controls**: any key, button, stick or hat for every action, several
  at once; Del takes the last one away, left/right steps AUTO or NONE.
- **Spinner**: sensitivity and a test (the direction: `spin_reverse` in
  `save/tempest.ini`).
- **Picture**: orientation, smoothing, steady game frames, the vector
  board's frame rate, size, position, mirroring, brightness and a test
  pattern.
- **Game settings**: the program (Atari's revision 3 or CAX 2026) and
  the cabinet's DIP switches (lives, bonus life, difficulty, coinage,
  language...). A new program takes effect when the menu closes: the
  board starts again. Under CAX 2026 the switch that set the 2-credit
  minimum sets whether the demo player can die.
- **Enhancements**: every effect on its own switch, or all off for the
  original look.
- On the first page: the sound volume and resetting the high scores.

Settings are kept in `save/tempest.ini`, high scores in `save/`.

## Choosing the wells

With Tempest Tubes' chip there, the player chooses after START, before
the choice of level (spinner or stick, FIRE or START; after 20 seconds
the one lit is taken):

- **Classic levels** (the factory setting)
- **Alternate 1**: classic 1-16, Tubes 17-32, and so on
- **Tempest Tubes**
- **Alternate 2**: Tubes 1-16, classic 17-32, and so on

Each has its own high score list (and each program its own four), shown
by the game for the wells last played; the VectorPie menu shows that list
too. The choice is remembered for the next game.

## Enhancements

All can be switched off one by one:

- the claw's lane lit
- a 3D warp starfield in the flight to the next level
- the tube flashing with the superzapper
- shots leaving short trails
- explosions throwing sparks
- the claw and hit enemies breaking apart
- the old tube's near rim left out in the flight once passed
- twinkling, softly coloured stars beside the tube
- the high score fireworks over the whole width
- ENHANCED flying in under the title
- SUPERZAPPER RECHARGE large in the middle of the screen
- the title drawn in the lettering of the cabinet's marquee

## Fixes in the game's program

The ROM files are never changed; the program is patched in memory:

- Atari's hidden copy protection is taken out. The original hides traps
  that quietly break the game deep into a run (a broken stack from level
  14, decimal arithmetic from level 20, a score byte counted up) if they
  decide the ROMs have been tampered with. Each is defused where it acts,
  with an instruction of the same length in cycles, so revision 3 keeps
  the cabinet's exact timing.
- In CAX 2026: player 2's million-point start bonus went astray (to a
  digit nobody shows); the flippers flipped from the wrong angle on the
  straight-line well (its line angles held CAX's table of level colours);
  levels 200 to 255 were shown as 100 to 155, and level 256 as 0 (the
  level now stops at 255).

## Sound

The two POKEYs are emulated and mixed by the VectorPie SDK, so the
cabinet menu's volume applies (the SDK counts a game's own sound stream
as music: **MUSIC VOLUME**), on top of the game's own VOLUME setting.

## Building

- PC (MSYS2, MinGW-w64 gcc, SDL2): `cmake -B build/pc` then
  `cmake --build build/pc`; in Git Bash put `/c/msys64/mingw64/bin` first
  in `PATH`.
- Raspberry Pi (clang and lld with a copy of the cabinet's system):
  `cmake -B build/pi -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-pi-clang.cmake`
  then `cmake --build build/pi`.
- The VectorPie SDK goes in `external/VectorPie`
  (https://github.com/Goldfinch2/VectorPie); this version was built with
  SDK 0.9.0, commit `b00d537`.
- Package: `external/VectorPie/sdk/tools/vp-pack/vp-pack.sh <folder>`
  on a folder named `tpenhanced` holding the Pi program and `package/*`.

`STATUS.md` holds the state of the work, `RESUME.md` notes for going on.

## With thanks

- Dave Theurer, who created Tempest at Atari in 1981.
- Dave Plummer (Dave's Garage), whose purple levels beyond the greens and
  seven-digit scoring came first.
- David Shuman ("Shupac"), whose Tempest CAX 2026 made the purple levels
  a full part of the game, with start on any level and levels in the
  high score table.
- Duncan Brown, for Tempest Tubes.

## Legal

*Tempest* is a trademark of Atari. This project holds no Atari code or
data: the program and the vector ROM are read from your own ROM set at
start-up. CAX 2026 ships as David Shuman's changes alone
(`src/rom/cax2026.c`, with his permission); what CAX moved within Atari's
program is copied from your ROMs. Tempest Tubes ships as the bytes of its
wells that differ from Atari's (`src/rom/tubes.c`, with permission).
