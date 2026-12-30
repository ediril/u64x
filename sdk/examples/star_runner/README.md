# Star Runner

A minimal playable game written in valid [Blood](https://github.com/anomalyco/blood) demonstrating the full `u64x_sdk` pipeline: native host testing (`blood test`), Blood-subset → C99 transpilation, native 6502 `.prg` compilation, single-PRG runtime fallback across Stock C64 / Standard Ultimate / Ultimate X, and zero-ROM browser playback via `u64x.wasm`.

## What It Demonstrates

- **2-frame animated spaceship sprite** with plasma laser cannon (Sprite 2) controlled via Port 2 joystick or keyboard (`WASD` / Arrow keys + Fire).
- **Target jewel:** shoot it with your laser to score (`SCORE:00`) and hear a SID chime — crashing your ship directly into it triggers a 2-frame fireball explosion, border flash, SID noise boom, and respawn.
- **Single-PRG graceful fallback (`std64.xmode_probe()`):**
  - **C64 / Standard Ultimate (`STD`):** 16-color palette, 63-byte single-color sprites, solid blue C64 character arena frame.
  - **Ultimate X (`ULX`):** 32-color palette, `24×21` 3-color hires spaceship (2 frames), `16×21` 7-color multicolor jewel, and `8×8` 4-color beveled steel tile border.
- **Differential arithmetic check:** `diff_checksum` runs in native `blood test` and on the 6502 at startup (`$033C–$033E`), verifying bit-for-bit identical wrapping/signed/cast/array results.

## Building & Running

All commands below assume you start inside `sdk/examples/star_runner/`.

### 1. Type-check and run native host tests
```sh
blood check
blood test
```

### 2. Build `star_runner.prg`
```sh
mkdir -p build
(cd ../.. && blood build --release -o examples/star_runner/build/u64x_sdk)
./build/u64x_sdk check-manifest u64x.toml
./build/u64x_sdk transpile src/main.blood -o build/star_runner.c
oscar64 -O2 -i=../../runtime -o=build/star_runner.prg build/star_runner.c
```

### 3. Run in native `u64x`
Set `U64X_ROM_DIR=/path/to/c64/roms` (or pass `--rom-dir <dir>`):

```sh
# Ultimate X mode
u64x --ultimate-x build/star_runner.prg

# Standard C64 Ultimate mode (same .prg, automatic fallback)
u64x --ultimate build/star_runner.prg

# Stock C64 mode
u64x build/star_runner.prg
```

**Controls:** Arrow keys + **Option (`⌥`) / Control (`⌃`) / Right Shift (`⇧`)** for Fire (Port 2 joystick), or `W`/`A`/`S`/`D` + **Space** (keyboard).

### 4. Run in a browser via `u64x.wasm` (no Commodore ROMs needed)
Copy a compiled `u64x.wasm` into `build/web/` alongside the browser shell and `.prg`:

```sh
mkdir -p build/web
cp ../../browser/index.html ../../browser/u64x_web.js build/web/
cp build/star_runner.prg build/web/game.prg
cp /path/to/u64x.wasm build/web/u64x.wasm
python3 -m http.server 8080 -d build/web
```

Open **`http://localhost:8080`** — move with **Arrow keys or WASD**, click the canvas to enable audio, and use the **C64 / Ultimate / Ultimate X** buttons below the screen to switch hardware profiles live.
