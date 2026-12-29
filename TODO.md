# TODO

Ordered work queue and milestone roadmap. The first unchecked item is next.

**Implemented:** Working directives (`AGENTS.md`), architectural baseline (`decisions/2026-12-28-platform-and-porting-strategy.md`), GPL-3.0 `LICENSE`, `THANKS.md`, Milestone 0 Blood/`TRX64` spike, Milestone 1 cycle-exact 6510 CPU & C64 PLA memory bus, Milestone 2 dual 6526 CIAs & single-cycle VIC-II (`viciisc`), Milestone 3 SID audio, keyboard/joystick, PRG loader & `u64x` CLI / macOS SDL2 frontend, and Milestone 4 `.crt` cartridges & cycle-accurate 1541 disk drive (`.d64`) (see `CHANGELOG.md`).

## Active Milestones

- [ ] **Milestone 5 — C64 Ultimate hardware extensions**
  - Port the Ultimate hardware extensions used by C64 Ultimate software (matching `TRX64` and Ultimate documentation):
    - Runtime-programmable 16-color RGB palette.
    - Turbo CPU speeds (up to 64 MHz) while preserving VIC timing.
    - REU (RAM Expansion Unit).
    - Ultimate Audio / dual SID stereo.
    - Ultimate Command Interface (UCI) basics.
  - **Checks:** Behavior tests verifying stock C64 software runs accurately and Ultimate features match documentation / `TRX64`.

## Deferred / Optional (Only When Needed)

- **X mode (optional enhancements with graceful fallback):** Deferred until C64 and C64 Ultimate emulation works end to end. Planned scope when revisited: opt-in 32 programmable active colors, 8 hardware sprites (keeping raster multiplexing, original collision detection, and original expansion; no blitter/flipping/rotation/scaling), 4 programmable sprite palettes, and separate 126-byte enhanced sprite modes (`24×21` 3-color hires, `16×21` 7-color multicolor) with developer-overridable fallbacks to standard 63-byte sprites so one PRG runs identically in gameplay/state on stock C64 Ultimate hardware.
- Additional disk drive formats (`.g64`, 1571/1581 `.d71`/`.d81`) and writable flash cartridge persistence.
- MCP server / JSON-RPC agent interface for AI-assisted C64/Ultimate game development.
- Standalone WebAssembly browser build for sharing playable games.
- `UE2-C64U-Emulator` RISC-V firmware host layer (`rv32` + `ue2-core`) if running unmodified Ultimate OS menus ever becomes necessary.
