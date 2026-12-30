# Changelog

All notable completed milestones and changes to `u64x_sdk` are recorded here.

## Unreleased

### SDK Milestone 0 — End-to-End Blood → 6502 PRG & Browser Proof of Concept (2026-12-29)
- Established independent, **MIT-licensed** SDK workspace (`LICENSE`, `README.md`, `SUBSET.md`, `workspace.blood`, `package.blood`, `docs/`) with zero dependency on emulator internals.
- Added `std64/` Blood API surface (`vic`/screen, input, 63-byte sprites, SID SFX, Ultimate X 32-color palette, 126-byte sprites, and 4-color `8×8` tiles) so game code passes `blood check` and runs native host tests via `blood test`.
- Added clean-room MIT C99/6502 hardware runtime (`runtime/u64x_rt.h`) isolating Oscar64 pragmas so the 6502 C backend stays replaceable (`cc65` / `llvm-mos`).
- Implemented `src/config.blood` (`u64x.toml` manifest parser separating `[hardware]` profiles from `[deployment]` formats), `src/lexer.blood`, and `src/transpile.blood` (Blood-subset → inspectable C99 transpiler with `file:line:col` diagnostics and wrapping-arithmetic parity).
- Built playable end-to-end example (`examples/star_runner/`) with 2-frame animated spaceship, WASD/joystick input, tiled arena background, collision scoring, differential arithmetic checksum, and single-PRG runtime degradation across Stock C64, Standard Ultimate, and Ultimate X.
- Added minimal HTML5 Canvas + WebAudio + keyboard player (`browser/index.html`, `browser/u64x_web.js`) for `u64x.wasm` with live C64 / Ultimate / Ultimate X switching, verified end-to-end in Google Chrome (`~2.8 ms/frame`, `0` console errors, bit-for-bit differential parity with native `blood test`).
