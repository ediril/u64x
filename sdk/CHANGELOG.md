# Changelog

All notable completed milestones and changes to `u64x_sdk` are recorded here.

## Unreleased

### Safe VIC Bank 2 Memory Map, Custom C64 RAM Charset & Star Runner Showcase Overhaul (2026-12-30)
- Moved `std64` runtime (`runtime/u64x_rt.h`) to **VIC Bank 2 (`$8000–$BFFF`)** with Oscar64's `main` region bounded to `$0880–$7FFF` (`#ifdef __OSCAR64C__`), giving SDK games 30 KB of collision-free code/data/stack RAM (`$0801–$0853` BASIC stub intact), 48 sprite blocks (`$8400–$8FFF`), hardware CHARGEN mirror (`$9000`), and a 2 KB custom RAM charset (`$A000–$A7FF`).
- Fixed `#ifdef __OSCAR64C__` in `runtime/u64x_rt.h` so `SEI`, CIA1/CIA2 IRQ masking (`$DC0D`/`$DD0D = $7F`), and region pragmas emit cleanly on real Commodore ROMs and VICE `x64sc`.
- Added `charset_init_ram`, `charset_set_glyph`, `sprite_set_multicolor`, `sfx_laser`, `sfx_hit`, `sfx_explode`, and `uci_set_std_color` to `std64` and `runtime/u64x_rt.h`, plus `if ... else if ... else` expression chaining in `src/transpile.blood`.
- Overhauled `examples/star_runner/` with 13 `16×21` 7-color Ultimate X sprites + matching 3-color multicolor C64 fallbacks, 60 `8×8` 4-color Ultimate X tiles + 73 custom 1 bpp C64 RAM charset fallbacks (full ringed Saturn, dithered nebulae, bulkhead frame, stars, and orbital deck rendered in both C64 and Ultimate X), banking hero starfighter, twin lasers, two animated enemies, enemy plasma orbs, and 3-stage fireball explosions — verified in native `blood test`, `u64x`, `u64x.wasm`, and VICE 3.10 `x64sc`.

### SDK Milestone 0 — End-to-End Blood → 6502 PRG & Browser Proof of Concept (2026-12-29)
- Established independent, **MIT-licensed** SDK workspace (`LICENSE`, `README.md`, `SUBSET.md`, `workspace.blood`, `package.blood`, `docs/`) with zero dependency on emulator internals.
- Added `std64/` Blood API surface (`vic`/screen, input, 63-byte sprites, SID SFX, Ultimate X 32-color palette, 126-byte sprites, and 4-color `8×8` tiles) so game code passes `blood check` and runs native host tests via `blood test`.
- Added clean-room MIT C99/6502 hardware runtime (`runtime/u64x_rt.h`) isolating Oscar64 pragmas so the 6502 C backend stays replaceable (`cc65` / `llvm-mos`).
- Implemented `src/config.blood` (`u64x.toml` manifest parser separating `[hardware]` profiles from `[deployment]` formats), `src/lexer.blood`, and `src/transpile.blood` (Blood-subset → inspectable C99 transpiler with `file:line:col` diagnostics and wrapping-arithmetic parity).
- Built playable end-to-end example (`examples/star_runner/`) with 2-frame animated spaceship, WASD/joystick input, tiled arena background, collision scoring, differential arithmetic checksum, and single-PRG runtime degradation across Stock C64, Standard Ultimate, and Ultimate X.
- Added minimal HTML5 Canvas + WebAudio + keyboard player (`browser/index.html`, `browser/u64x_web.js`) for `u64x.wasm` with live C64 / Ultimate / Ultimate X switching, verified end-to-end in Google Chrome (`~2.8 ms/frame`, `0` console errors, bit-for-bit differential parity with native `blood test`).
