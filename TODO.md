# TODO

Ordered work queue and milestone roadmap. The first unchecked item is next.

**Implemented:** Working directives (`AGENTS.md`), architectural baseline (`decisions/2026-12-28-platform-and-porting-strategy.md`), GPL-3.0 `LICENSE`, `THANKS.md`, Milestone 0 Blood/`TRX64` spike, Milestone 1 cycle-exact 6510 CPU & C64 PLA memory bus, Milestone 2 dual 6526 CIAs & single-cycle VIC-II (`viciisc`), Milestone 3 SID audio, keyboard/joystick, PRG loader & `u64x` CLI / macOS SDL2 frontend, Milestone 4 `.crt` cartridges & cycle-accurate 1541 disk drive (`.d64`), and Milestone 5 C64 Ultimate hardware extensions + real-world Ultimate software validation (see `CHANGELOG.md`).

## Active Milestones

- [ ] **Milestone 6 — X mode (optional enhancements with graceful fallback)**
  - Opt-in 32 programmable active colors, 8 hardware sprites (keeping raster multiplexing, original collision detection, and original expansion; no blitter/flipping/rotation/scaling), 4 programmable sprite palettes, and separate 126-byte enhanced sprite modes (`24×21` 3-color hires, `16×21` 7-color multicolor) with developer-overridable fallbacks to standard 63-byte sprites so one PRG runs identically in gameplay/state on stock C64 Ultimate hardware.

## Deferred / Optional (Only When Needed)

- Standalone WebAssembly browser build for sharing playable games (best tackled once X mode is in place).
- MCP server / JSON-RPC agent interface for AI-assisted C64/Ultimate game development.
- Additional disk/tape formats (`.g64`, 1571/1581 `.d71`/`.d81`, `.tap`/`.t64`) and writable `.d64` / flash cartridge save persistence.
- NTSC VIC-II timing model.
- `UE2-C64U-Emulator` RISC-V firmware host layer (`rv32` + `ue2-core`) if running unmodified Ultimate OS menus ever becomes necessary.
