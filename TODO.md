# TODO

Ordered work queue and milestone roadmap. The first unchecked item is next.

**Implemented:** Working directives (`AGENTS.md`), architectural baseline (`decisions/2026-12-28-platform-and-porting-strategy.md`), and this queue. No emulator code yet.

## Active Milestones

- [ ] **Milestone 0 — Blood toolchain & `TRX64` baseline spike**
  - Install Blood (`v0.0.26`) on macOS arm64 and verify `blood check`, `blood test`, and `blood run`.
  - Add GPL-3.0 `LICENSE` and upstream `THANKS.md` attributions (`TRX64`, `VICE`).
  - Run a small isolated Blood spike checking `u8`/`u16` wrapping arithmetic, bit ops, fixed-size arrays, chip-state ownership, explicit effects (`needs`/`provide`), synthetic cycle-loop throughput (testing the 1 MHz vs. 64 MHz hypothesis), WASM target status, and macOS framebuffer/audio or SDL C FFI options.
  - Inspect `TRX64`'s `c64_6510core.rs`, `cpu.rs`, `tables.rs`, and `full_sc.rs`, then agree on Milestone 1's architecture (behavior, representation, owners, entry paths, checks, and concrete cycle walk-through) before writing emulator code.

- [ ] **Milestone 1 — Cycle-stepped 6510 CPU & C64 memory bus**
  - Port `TRX64`'s cycle-exact MOS 6510 CPU (documented + undocumented opcodes, `$0000`/`$0001` I/O port banking, IRQ/NMI/RDY/BA cycle stealing) and C64 memory map (64 KB RAM, BASIC/KERNAL/CHARGEN ROM slots, I/O window).
  - **Checks:** Black-box unit/integration tests for instructions, flags, banking transitions, interrupts, and cycle counts, verified against standard 6502/6510 test suites and `TRX64` / VICE `x64sc` traces.

- [ ] **Milestone 2 — Dual 6526 CIAs & single-cycle VIC-II (`viciisc`) → bootable C64 BASIC**
  - Port `TRX64`'s `ciacore.rs` / `c64cia.rs` and `vic.rs` / `vic_draw.rs` / `render.rs` to boot unmodified local C64 ROMs to the `READY.` BASIC prompt with cycle-accurate bad lines, sprites, scrolling, and raster IRQs.
  - **Checks:** Deterministic headless boot test reaching `READY.` in screen memory; frame-by-frame / line-by-line parity checks against `TRX64` and VICE `x64sc` on raster/sprite test programs.

- [ ] **Milestone 3 — SID audio, keyboard/joystick, PRG loader & `u64x` CLI / macOS frontend**
  - Port SID audio (`sid.rs` / evaluate reSID integration), keyboard matrix, joystick ports, and PRG loading.
  - Add the `u64x` CLI (headless runner/debugger) and interactive macOS window + real-time audio output.
  - **Checks:** Playable C64 PRG games/demos interactively and deterministic headless execution/capture tests.

- [ ] **Milestone 4 — Standard mode complete (C64 Ultimate hardware extensions)**
  - Port the Ultimate hardware extensions used by C64 Ultimate software (matching `TRX64` and Ultimate documentation):
    - Runtime-programmable 16-color RGB palette.
    - Turbo CPU speeds (up to 64 MHz) while preserving VIC timing.
    - REU (RAM Expansion Unit).
    - Ultimate Audio / dual SID stereo.
    - Ultimate Command Interface (UCI) basics.
  - **Checks:** Behavior tests verifying stock C64 software runs accurately in Standard mode and Ultimate features match documentation / `TRX64`.

- [ ] **Milestone 5 — X mode (optional enhancements with graceful fallback)**
  - Layer opt-in X-mode hardware registers on top of Standard mode so a single PRG runs with identical gameplay, game state, and save files in both Standard mode and X mode:
    - **Active palette:** 32 programmable colors (with defined 16-color fallbacks; confirm master palette depth—9-bit 512-color vs. full RGB—when designing registers).
    - **Hardware sprites (keep 8 sprites):** Retain raster-based sprite multiplexing, original collision detection, and original expansion; no hardware blitter, flipping, rotation, or arbitrary scaling.
    - **Enhanced sprite palettes & modes:** 4 independently selectable programmable sprite palettes and two 126-byte (6 bytes/row) enhanced modes alongside stock 63-byte modes:
      - X hires: `24×21`, 3 visible colors + transparency.
      - X multicolor: `16×21`, 7 visible colors + transparency (3 bpp).
    - **Graceful fallback model:** Retain standard 63-byte sprite data as the base representation and store enhanced 126-byte graphics separately (substituted when X mode is enabled), with explicit developer-overridable fallback mappings for sprites and extra palette entries.
    - **Rules for any future X add-on:** (1) Standard mode stays faithful to C64 Ultimate hardware, (2) X mode is opt-in, (3) every enhanced feature has a defined fallback, (4) developers can override auto-generated fallbacks, (5) gameplay/state stay independent of visual enhancements, (6) existing software is unaffected. Let real games and apps drive further extensions rather than over-specifying upfront.
  - **Checks:** Instant mode toggle (`standard` ↔ `x`) in `u64x` verifying identical gameplay/state and fallback visuals from the same PRG, plus regression checks that stock C64/Ultimate software is unchanged.

## Deferred / Optional (Only When Needed)

- 1541/1581 disk drive & IEC serial bus emulation (`TRX64`'s `drive.rs` / `iec.rs` / `gcr.rs`).
- MCP server / JSON-RPC agent interface for AI-assisted C64/Ultimate game development.
- Standalone WebAssembly browser build for sharing playable games.
- `UE2-C64U-Emulator` RISC-V firmware host layer (`rv32` + `ue2-core`) if running unmodified Ultimate OS menus ever becomes necessary.
