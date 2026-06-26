# Shrine Nightfall

A compact SGDK/Marsdev Mega Drive bullet-hell STG prototype inspired by Touhou-style structure.

## Controls

- D-pad: move
- A: shoot
- B: bomb / bullet clear
- C: focus / slow movement
- Start: start, pause, retry

## Game flow

The first stage has a short scrolling mid-stage, several fairy waves, a midboss-style enemy, a warning transition, and a multi-phase boss fight:

1. aimed + ring non-spell
2. rotating spiral spell
3. alternating fan non-spell
4. denser final spell

## Build

This project uses the local Marsdev SGDK toolchain:

```sh
make clean
make
```

On this machine, compilation reaches `out/release/rom.bin`, but the final SGDK ROM padding/checksum step requires a Java runtime for `sizebnd.jar`. If Java is not installed, `make` stops at `padROM` after producing the unpadded ROM at:

```text
out/release/rom.bin
```

Install a Java runtime or run the SGDK padding tool manually to produce the final `out/rom.bin`.

## Notes

To avoid requiring Java-based `rescomp.jar` during early iteration, the current prototype uses inline C palette/tile resources in `src/resources.c` instead of `res/resources.res`.
