# TODO

Ordered work queue for `u64x_sdk`. The first unchecked item is next.

Every improvement below aims to make **Ultimate X** development smooth and expressive without sacrificing the single-PRG graceful fallback path to **stock C64** and **Standard C64 Ultimate**.

**Implemented:** MIT-licensed independent workspace (`workspace.blood`, `package.blood`), `std64` Blood API surface, clean-room C99/6502 runtime (`runtime/u64x_rt.h`), `u64x.toml` manifest parser (`[hardware]` vs `[deployment]`), minimal Blood-subset → C99 transpiler with source diagnostics (`src/`), `SUBSET.md` + `docs/`, `examples/star_runner`, and `browser/` WebAssembly shell (see `CHANGELOG.md`).

## Active Milestones

- [ ] **SDK Milestone 1 — CLI workflow (`new`/`build`/`run`/`package`), rich asset/fallback pipeline & core SDK fixes**
  - **Per-target build pipeline & CLI (`u64x_sdk` / `u64x` integration):**
    - Unified `new` / `build` / `run` / `package` commands honoring `u64x.toml` (`[hardware]` vs `[deployment]`).
    - **Per-target builds by default (`--target c64|ultimate|ultimatex|browser`, `--all`):** emit lean, mode-specific `.prg` outputs (`<name>-c64.prg`, `<name>-ultimate.prg`, `<name>-ultimatex.prg`) from one Blood codebase with compile-time target flags stripping unused UCI code and unused assets so stock C64 and Standard Ultimate never waste 64 KB RAM on Ultimate X data; support `--target browser` offline itch.io ZIP packaging (`index.html`, `u64x_web.js`, `u64x.wasm`, `game.prg` built for `[browser] hardware`), plus an optional `--universal` flag for small single-PRG / live multi-mode demos.
    - Build-time memory map and cycle/size reports, plus a dedicated `skill/SKILL.md` for AI-assisted game development.
  - **Common-artwork asset converter & high-quality C64 / Ultimate fallbacks:**
    - Convert common source artwork (PNG/sheets) into Ultimate X assets (`24×21` 3-color hires & `16×21` 7-color multicolor 126-byte sprites, `8×8` 4-color 16-byte tiles, 32-color palettes) **and** genuinely strong Standard fallbacks rather than 1-color silhouettes and raw PETSCII blocks:
      - Automatic **3-color multicolor 63-byte fallback sprites** (`$D01C`, picking the best 2 shared colors + 1 per-sprite color) with developer override support (including optional 2-sprite hires+multicolor overlays).
      - Automatic **custom 8-byte C64 fallback charsets** (2-color crisp hires or 4-color multicolor tiles) instead of solid PETSCII blocks.
      - Automatic **16-color RGB palette loading on Standard Ultimate** (`UCI $51–$54`) from the game's 32-color palette, while stock C64 maps to the nearest fixed 16 C64 colors.
  - **SDK & transpiler friction to fix (U64X / Blood SDK choices):**
    - Multi-file Blood transpilation so games split cleanly into modules (`assets.blood`, `player.blood`, `level.blood`).
    - Compile-time ASCII → C64 screen-code string literals (`std64.print(col, row, "SCORE:", color)`) instead of manual byte arrays.
    - Unified `std64` presentation wrappers so game code doesn't duplicate Standard vs. Ultimate X call sites (`screen_put` + `xmode_set_tile_cell`, `sprite_copy_63` + `xmode_bind_sprite`).
    - Expand transpiler subset ergonomics as needed (`match`, inclusive ranges `0..=N`, method calls, `const` bitmask folding, inline 6502 `asm`).
    - Evaluate flat static lowering vs. `mut GameState*` indirection for hot 1 MHz C64 loops while keeping native `blood test` purity.
  - **C64 / Ultimate hardware plumbing to solve once in the SDK (inherent C64 / Ultimate constraints):**
    - Safe VIC-II memory map & linker region reservation (moving VIC bank to `$C000–$FFFF` or `$4000–$7FFF` so programs >6 KB never collide with sprite/charset RAM at `$2000`).
    - `std64` wrappers for Ultimate turbo (`$D031`), REU DMA bulk asset streaming (`$DF00–$DF0A`), raster IRQ hooks / per-scanline palette splits, sprite multiplexing (>8 sprites), and a per-frame SID SFX/music voice arbitrator.
  - **Browser (`u64x.wasm`) polish (U64X deployment choices):**
    - Upgrade `browser/u64x_web.js` audio queueing to an `AudioWorklet` ring buffer for glitch-free continuous SID music.
    - Full C64 keyboard matrix + browser Gamepad API mapping in `u64x_web.js`.
    - Profile 48–64 MHz Ultimate turbo + 8-voice PCM performance in WASM.

- [ ] **SDK Milestone 2 — Amiga-benchmark single-scene showcases & incremental SDK expansion**
  - Build small single-scene prototypes in Blood (Turrican-inspired shooter, Shadow of the Beast-inspired parallax forest, Lotus-inspired raster racer, Kick Off II-inspired top-down pitch) running identically in C64, Standard Ultimate, and Ultimate X.
  - Pair a **genuinely strong C64 / Standard Ultimate fallback** (multicolor sprites, custom charsets, Ultimate 16-color RGB palettes) with **rich Ultimate X visuals**; if the visual gap looks too narrow on a showcase, push the Ultimate X art and effects further so its hardware advantages (sharp `24×21`/`16×21` sprites, `8×8` 4-color tiles, 1,024 chars, 32 colors, raster palette splits) are unmistakable.
  - Let real showcase needs drive any remaining SDK modules (REU-backed `128×128` tilemap scrolling, REU asset/dialogue paging, camera helpers, sprite animation) and validate whether any further Ultimate X hardware extensions are warranted.

- [ ] **SDK Milestone 3 — Additional 6502 C compiler backends (optional)**
  - Add permissive-runtime backend support (`cc65` zlib or `llvm-mos` Apache-2.0 with LLVM exception) alongside `oscar64` (whose bundled `crt.c` is GPL-3.0 with no runtime exception) for developers shipping closed-source `.prg` releases.
