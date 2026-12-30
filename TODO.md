# TODO

agy --conversation=360971f4-cecc-465d-a4fd-b33841309bb0

Single ordered work queue and milestone roadmap for `u64x` (emulator + `sdk/`). The first unchecked item is next.

**Implemented:** Working directives (`AGENTS.md`), architectural baseline (`decisions/2026-12-28-platform-and-porting-strategy.md`), GPL-3.0 `LICENSE`, `THANKS.md`, Milestone 0 Blood/`TRX64` spike, Milestone 1 cycle-exact 6510 CPU & C64 PLA memory bus, Milestone 2 dual 6526 CIAs & single-cycle VIC-II (`viciisc`), Milestone 3 SID audio, keyboard/joystick, PRG loader & `u64x` CLI / macOS SDL2 frontend, Milestone 4 `.crt` cartridges & cycle-accurate 1541 disk drive (`.d64`), Milestone 5 C64 Ultimate hardware extensions + real-world Ultimate software validation, Milestone 6 opt-in Ultimate X sprites/32-color mode, Milestone 7 Ultimate X Tile Mode & per-scanline raster palettes, WebAssembly `u64x.wasm` core build with clean-room standalone `.prg` boot stub, GeoUltra hardware support (Megabyter `.crt` Type 86, Commodore 1351 mouse on Port 1 + macOS SDL2 capture, UCI DOS write/REU save commands — verified booting `geoultra64.crt` v0.9.6-beta7 to full desktop), and `sdk/` Milestone 0 (MIT Blood-subset → C99 transpiler, `std64` with safe VIC Bank 2 `$8000–$BFFF` memory map, custom `$A000` RAM charset, multicolor sprites, `examples/star_runner` verified on VICE 3.10, and browser shell) — see `CHANGELOG.md` and `sdk/CHANGELOG.md`.

## Active Milestones

- [ ] **C64 & Ultimate OS compatibility & showcases (GeoUltra, C64 OS, GEOS / GDOS64 / MegaPatch 3, Contiki, LUnix & newer C64 OSes)**
  - **GeoUltra (`xahmol/geoultra`) optional follow-ups** *(core boot, desktop, 1351 mouse, 16 MB REU, theme palettes, and UCI DOS persistence implemented)*:
    - UCI Network target (`$03`) for `gush` networking / NTP sync and IEC printer (Bus ID 4, Epson FX-80/JX-80).
  - **Showcase & validate additional C64 / Ultimate OSes on `u64x`:**
    - **C64 OS** (modern mouse-driven desktop, REU app switching, mass-storage / IEC drive requirements as needed).
    - **GEOS 2.0 / GDOS64 / MegaPatch 3** (1351 mouse, REU, and 1581 `.d81` / writable disk support as needed).
    - **Contiki**, **LUnix (LNG)**, and emerging modern C64 / Ultimate OSes (networking / RR-Net or UCI network as needed).

- [ ] **SDK Milestone 1 — Per-target CLI workflow (`new`/`build`/`run`/`package`), rich asset/fallback pipeline & core SDK fixes**
  - *Every improvement keeps Ultimate X expressive without sacrificing graceful degradation to stock C64 and Standard C64 Ultimate.*
  - **Per-target build pipeline & CLI (`u64x_sdk` / `u64x` integration):**
    - Unified `new` / `build` / `run` / `package` commands honoring `u64x.toml` (`[hardware]` vs `[deployment]`).
    - **Per-target builds by default (`--target c64|ultimate|ultimatex|browser`, `--all`):** emit lean, mode-specific `.prg` outputs (`<name>-c64.prg`, `<name>-ultimate.prg`, `<name>-ultimatex.prg`) from one Blood codebase with compile-time target flags stripping unused UCI code and unused assets so stock C64 and Standard Ultimate never waste 64 KB RAM on Ultimate X data; support `--target browser` offline itch.io ZIP packaging (`index.html`, `u64x_web.js`, `u64x.wasm`, `game.prg` built for `[browser] hardware`), plus an optional `--universal` flag for small single-PRG / live multi-mode demos.
    - Build-time memory map and cycle/size reports, plus a dedicated `sdk/skill/SKILL.md` for AI-assisted game development.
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
    - `std64` wrappers for Ultimate turbo (`$D031`), REU DMA bulk asset streaming (`$DF00–$DF0A`), raster IRQ hooks / per-scanline palette splits, sprite multiplexing (>8 sprites), and a 50 Hz per-frame SID SFX/music voice arbitrator (pitch envelopes & filter sweeps).
  - **Browser (`u64x.wasm`) polish (U64X deployment choices):**
    - Upgrade `sdk/browser/u64x_web.js` audio queueing to an `AudioWorklet` ring buffer for glitch-free continuous SID music.
    - Full C64 keyboard matrix + browser Gamepad API mapping in `sdk/browser/u64x_web.js`.
    - Profile 48–64 MHz Ultimate turbo + 8-voice PCM performance in WASM.

- [ ] **Amiga-benchmark 2D showcases & 3D rendering investigation**
  - **2D single-scene showcases (in Blood via `sdk/`):**
    - Build small single-scene prototypes (Turrican-inspired shooter, Shadow of the Beast-inspired parallax forest, Lotus-inspired raster racer, Kick Off II-inspired top-down pitch) running identically in C64, Standard Ultimate, and Ultimate X.
    - Pair a **genuinely strong C64 / Standard Ultimate fallback** (multicolor sprites, custom charsets, Ultimate 16-color RGB palettes) with **rich Ultimate X visuals**; if the visual gap looks too narrow on a showcase, push the Ultimate X art and effects further so its hardware advantages (`24×21`/`16×21` sprites, `8×8` 4-color tiles, 1,024 chars, 32 colors, raster palette splits) are unmistakable.
    - Let real showcase needs drive any remaining SDK modules (REU-backed `128×128` tilemap scrolling, REU asset/dialogue paging, camera helpers, sprite animation) and validate whether any further Ultimate X hardware extensions are warranted.
  - **3D graphics & rendering investigation:**
    - Benchmark 3D techniques on **existing** hardware first (`64 MHz` 6510 + `16 MB REU` + Ultimate X's 1,000-tile `320×200` 4-color-per-cell bitmap via `X_CMD_LOAD_TILES_REU`, degrading to C64 `160×200` multicolor / `320×200` hires bitmap): flat-shaded/dithered polygons (*Another World*, *Stunt Car Racer*, *Frontier*), textured raycasting (*Wolf3D* / *Mood*), pseudo-3D road + sprite scaling (*Lotus* / *OutRun*), and heightmap voxels.
    - Evaluate empirically whether existing tile-bitmap mode is sufficient for smooth 25–50 fps Amiga-class 3D, or whether `8×8` cell ramp clash warrants investigating an optional chunky framebuffer mode with clean C64 multicolor fallback.

- [ ] **Prebuilt binary releases on GitHub (macOS Apple Silicon + Linux `x86_64` / `arm64`)**
  - Build and upload releases locally (no GitHub Actions) via a local packaging script (`scripts/build-release.sh` + `scripts/Dockerfile.linux`) and `gh release create` with `SHA256SUMS.txt`.
  - Add `linux: Link` (`c/sdl_host.c`, `SDL2`, `m`) to `package.blood` and build Linux `x86_64` + `arm64` binaries locally via container with `BLOOD_CPU=generic` and system `libSDL2-2.0.so.0`.
  - Bundle `lib/libSDL2-2.0.0.dylib` (rewritten to `@executable_path/lib/libSDL2-2.0.0.dylib` + ad-hoc `codesign`) in the macOS ARM64 tarball so macOS users don't need Homebrew SDL2 installed.
  - Document prebuilt downloads, macOS quarantine command, Linux `libsdl2` runtime package, and Linux build steps in `README.md`.

- [ ] **SDK Milestone 3 — Additional 6502 C compiler backends (optional)**
  - Add permissive-runtime backend support (`cc65` zlib or `llvm-mos` Apache-2.0 with LLVM exception) alongside `oscar64` (whose bundled `crt.c` is GPL-3.0 with no runtime exception) for developers shipping closed-source `.prg` releases.

## Deferred / Optional Emulator Work (Add Only When Real Software Needs It)

- Optional `640×200` / `80×25` hires/text mode for productivity tools, text adventures, and strategy games (revisit after 320×200 showcases).
- Host USB gamepad (`SDL_GameController`), mouse, and multi-button input extensions (mirroring primary directions/Fire onto CIA1 `$DC00`/`$DC01`).
- MCP server / JSON-RPC agent interface.
- Additional disk/tape formats (`.g64`, 1571/1581 `.d71`/`.d81`, `.tap`/`.t64`) and writable `.d64` / flash cartridge save persistence.
- NTSC VIC-II timing model.
- `UE2-C64U-Emulator` RISC-V firmware host layer (`rv32` + `ue2-core`) if running unmodified Ultimate OS menus ever becomes necessary.
