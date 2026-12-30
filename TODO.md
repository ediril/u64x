# TODO

Ordered work queue and milestone roadmap. The first unchecked item is next.

**Implemented:** Working directives (`AGENTS.md`), architectural baseline (`decisions/2026-12-28-platform-and-porting-strategy.md`), GPL-3.0 `LICENSE`, `THANKS.md`, Milestone 0 Blood/`TRX64` spike, Milestone 1 cycle-exact 6510 CPU & C64 PLA memory bus, Milestone 2 dual 6526 CIAs & single-cycle VIC-II (`viciisc`), Milestone 3 SID audio, keyboard/joystick, PRG loader & `u64x` CLI / macOS SDL2 frontend, Milestone 4 `.crt` cartridges & cycle-accurate 1541 disk drive (`.d64`), Milestone 5 C64 Ultimate hardware extensions + real-world Ultimate software validation, Milestone 6 opt-in Ultimate X sprites/32-color mode, and Milestone 7 Ultimate X Tile Mode & per-scanline raster palettes (see `CHANGELOG.md`).

## Active Milestones

- [ ] **Amiga-benchmark single-scene showcases & SDK exploration**
  - Build small C64 / Standard Ultimate / Ultimate X single-scene prototypes (Turrican-inspired shooter, Shadow of the Beast-inspired parallax forest, Lotus-inspired raster racer, Kick Off II-inspired top-down pitch) to validate hardware sufficiency and separate SDK conveniences (REU-backed scrolling, REU paging, camera/animation helpers) from genuine emulator needs.
- [ ] **WebAssembly browser build**
  - Compile `u64x` core to `wasm32` with a minimal HTML5 Canvas + WebAudio + keyboard/gamepad shell so C64, C64 Ultimate, and Ultimate X `.prg` games and showcases run directly in a browser.

## Deferred / Optional (Only When Needed)

- Optional `640×200` / `80×25` hires/text mode for productivity tools, text adventures, and strategy games (revisit after the 320×200 showcases).
- Host USB gamepad (`SDL_GameController`), mouse, and multi-button input extensions (mirroring primary directions/Fire onto CIA1 `$DC00`/`$DC01`).
- MCP server / JSON-RPC agent interface for AI-assisted C64/Ultimate/X-mode game development.
- Additional disk/tape formats (`.g64`, 1571/1581 `.d71`/`.d81`, `.tap`/`.t64`) and writable `.d64` / flash cartridge save persistence.
- NTSC VIC-II timing model.
- `UE2-C64U-Emulator` RISC-V firmware host layer (`rv32` + `ue2-core`) if running unmodified Ultimate OS menus ever becomes necessary.
