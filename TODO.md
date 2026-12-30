# TODO

Ordered work queue and milestone roadmap. The first unchecked item is next.

**Implemented:** Working directives (`AGENTS.md`), architectural baseline (`decisions/2026-12-28-platform-and-porting-strategy.md`), SDK architecture (`decisions/2026-12-29-sdk-architecture.md`), GPL-3.0 `LICENSE`, `THANKS.md`, Milestone 0 Blood/`TRX64` spike, Milestone 1 cycle-exact 6510 CPU & C64 PLA memory bus, Milestone 2 dual 6526 CIAs & single-cycle VIC-II (`viciisc`), Milestone 3 SID audio, keyboard/joystick, PRG loader & `u64x` CLI / macOS SDL2 frontend, Milestone 4 `.crt` cartridges & cycle-accurate 1541 disk drive (`.d64`), Milestone 5 C64 Ultimate hardware extensions + real-world Ultimate software validation, Milestone 6 opt-in Ultimate X sprites/32-color mode, Milestone 7 Ultimate X Tile Mode & per-scanline raster palettes, and SDK Milestone 0 end-to-end Blood → 6502 PRG + `u64x.wasm` browser proof of concept (see `CHANGELOG.md`).

## Active Milestones

- [ ] **SDK Milestone 1 — `u64x` CLI integration (`new`/`build`/`run`/`package`), `u64x.toml`, asset fallback pipeline & AI agent skill**
  - Integrate `u64x new|build|run|package` with `[hardware]` vs `[deployment]` manifest, common-artwork fallback generator (standard + enhanced sprites/tiles + palette reduction with overrides), memory/performance build reports, offline itch.io ZIP packaging, and `sdk/skill/SKILL.md`.
- [ ] **Amiga-benchmark single-scene showcases & incremental SDK expansion**
  - Build small C64 / Standard Ultimate / Ultimate X single-scene prototypes in Blood using `sdk/` (Turrican-inspired shooter, Shadow of the Beast-inspired parallax forest, Lotus-inspired raster racer, Kick Off II-inspired top-down pitch) to validate hardware sufficiency and drive SDK modules (REU-backed scrolling, REU paging, SID SFX, camera/animation helpers).

## Deferred / Optional (Only When Needed)

- Optional `640×200` / `80×25` hires/text mode for productivity tools, text adventures, and strategy games (revisit after the 320×200 showcases).
- Host USB gamepad (`SDL_GameController`), mouse, and multi-button input extensions (mirroring primary directions/Fire onto CIA1 `$DC00`/`$DC01`).
- MCP server / JSON-RPC agent interface for AI-assisted C64/Ultimate/X-mode game development.
- Additional disk/tape formats (`.g64`, 1571/1581 `.d71`/`.d81`, `.tap`/`.t64`) and writable `.d64` / flash cartridge save persistence.
- NTSC VIC-II timing model.
- `UE2-C64U-Emulator` RISC-V firmware host layer (`rv32` + `ue2-core`) if running unmodified Ultimate OS menus ever becomes necessary.
