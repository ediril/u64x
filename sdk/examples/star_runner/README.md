# Star Runner

A minimal playable game written in valid [Blood](https://github.com/anomalyco/blood) demonstrating the full `u64x_sdk` pipeline: native host testing (`blood test`), Blood-subset → C99 transpilation, native 6502 `.prg` compilation, single-PRG runtime fallback across Stock C64 / Standard Ultimate / Ultimate X, and zero-ROM browser playback via `u64x.wasm`.

## What It Demonstrates

- **Banking Hero Starfighter** with 2-frame flickering afterburners, left/right banking sprites, and twin wingtip plasma lasers (Port 2 joystick or `WASD` / Arrow keys + Fire).
- **Two animated enemies & hazards:** a swooping **Cyber-Wasp Interceptor** that fires plasma orbs and a patrolling **Armored Star-Drone**. Shooting either triggers a dedicated 3-stage billowing fireball explosion (`SCORE:00` / `HI:00`) and SID crunch; crashing into an enemy or plasma orb explodes your ship with a border flash, SID noise boom, and respawn.
- **Single-PRG graceful fallback (`std64.xmode_probe()`):**
  - **Stock C64 (`C64`):** 16-color palette, 3-color multicolor 63-byte sprites (`$D01C`) + hires twin lasers, and a custom 2 KB RAM character set (`$A000`, 73 1 bpp hires glyphs) rendering the full ringed Saturn, dithered nebulae, beveled bulkhead frame, crisp stars, and orbital deck silhouette.
  - **Standard Ultimate (`U64`):** adds a deep-space midnight background via UCI Control (`$04/$53`).
  - **Ultimate X (`U64X`):** 32-color palette, 13 bound `16×21` **7-color** enhanced sprites across 4 sprite palettes, and 60 `8×8` **4-color** background tiles across 8 tile palettes upgrading the exact same scene in place.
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
