# TODO

Ordered emulator work queue and milestone roadmap. The first unchecked item is next. (For the standalone SDK roadmap, see `sdk/TODO.md`.)

**Implemented:** Working directives (`AGENTS.md`), architectural baseline (`decisions/2026-12-28-platform-and-porting-strategy.md`), GPL-3.0 `LICENSE`, `THANKS.md`, Milestone 0 Blood/`TRX64` spike, Milestone 1 cycle-exact 6510 CPU & C64 PLA memory bus, Milestone 2 dual 6526 CIAs & single-cycle VIC-II (`viciisc`), Milestone 3 SID audio, keyboard/joystick, PRG loader & `u64x` CLI / macOS SDL2 frontend, Milestone 4 `.crt` cartridges & cycle-accurate 1541 disk drive (`.d64`), Milestone 5 C64 Ultimate hardware extensions + real-world Ultimate software validation, Milestone 6 opt-in Ultimate X sprites/32-color mode, Milestone 7 Ultimate X Tile Mode & per-scanline raster palettes, and WebAssembly `u64x.wasm` core build with clean-room standalone `.prg` boot stub (see `CHANGELOG.md`).

## Active Milestones

- [ ] **C64 & Ultimate OS compatibility & showcases (GeoUltra, C64 OS, GEOS / GDOS64 / MegaPatch 3, Contiki, LUnix & newer C64 OSes)**
  - **GeoUltra (`xahmol/geoultra`) hardware prerequisites:**
    - Add **Megabyter** `.crt` mapper (Hardware Type 86: `$DE00` 8 KB ROML bank select, `$DE02` `$00` on / `$02` off) in `src/cart.blood`.
    - Add **Commodore 1351 proportional mouse** emulation on Control Port 1 (SID `$D419`/`$D41A` `POTX`/`POTY` + Port 1 left/right buttons) wired to macOS SDL2 mouse capture (shared by GeoUltra, C64 OS, and GEOS).
    - Add **UCI DOS write commands** (`WRITE_DATA`, `SAVE_REU`, `CREATE_DIR`, `DELETE_FILE`, `RENAME_FILE`) in `src/uci.blood` so GeoUltra disk write-back, settings, and hibernation persist to `--uci-dir`.
    - Optional follow-ups for full GeoUltra features: UCI Network target (`$03`) for `gush`/NTP and IEC printer (Bus ID 4, Epson FX-80/JX-80).
  - **Showcase & validate additional C64 / Ultimate OSes on `u64x`:**
    - **GeoUltra** (desktop, `gush`, REU drives, Ultimate 64 MHz turbo & theme palettes).
    - **C64 OS** (modern mouse-driven desktop, REU app switching, mass-storage / IEC drive requirements as needed).
    - **GEOS 2.0 / GDOS64 / MegaPatch 3** (1351 mouse, REU, and 1581 `.d81` / writable disk support as needed).
    - **Contiki**, **LUnix (LNG)**, and emerging modern C64 / Ultimate OSes (networking / RR-Net or UCI network as needed).

## Deferred / Optional Emulator Work (Add Only When Real Software Needs It)

- Optional `640×200` / `80×25` hires/text mode for productivity tools, text adventures, and strategy games (revisit after 320×200 showcases).
- Host USB gamepad (`SDL_GameController`), mouse, and multi-button input extensions (mirroring primary directions/Fire onto CIA1 `$DC00`/`$DC01`).
- MCP server / JSON-RPC agent interface.
- Additional disk/tape formats (`.g64`, 1571/1581 `.d71`/`.d81`, `.tap`/`.t64`) and writable `.d64` / flash cartridge save persistence.
- NTSC VIC-II timing model.
- `UE2-C64U-Emulator` RISC-V firmware host layer (`rv32` + `ue2-core`) if running unmodified Ultimate OS menus ever becomes necessary.
