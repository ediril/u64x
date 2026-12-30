# u64x

> *Preserve the constraints that inspire creativity. Remove the ones that merely cause inconvenience.*

A cycle-accurate Commodore 64 and C64 Ultimate emulator in [Blood](https://github.com/anomalyco/blood), ported incrementally from [`Jondalar/TRX64`](https://github.com/Jondalar/TRX64) (itself a source-faithful Rust port of [VICE](https://vice-emu.sourceforge.io/)).

![u64x booting and running International Karate+ from a 1541 .d64 disk image](social/u64x-ik-plus-demo.gif)

- **Current focus** — faithful Commodore 64 and C64 Ultimate emulation (cycle-accurate stock C64 core plus Ultimate hardware extensions: programmable 16-color palette, turbo up to 64 MHz, REU, Ultimate Audio, and UCI).
- **Future (deferred)** — optional X-mode presentation enhancements with graceful fallback to stock C64 Ultimate hardware, shelved until C64 + Ultimate emulation works end to end.
- **Repository and CLI** — `u64x`.

## Status & Feature Support

Core Commodore 64, C64 Ultimate, and opt-in X mode (Milestones 0–6) are implemented and tested.

- **Core Commodore 64**
  - [x] Cycle-accurate MOS 6510 CPU (all 256 documented & illegal opcodes, BCD, `JAM`)
  - [x] C64 PLA memory banking (`$0000`/`$0001`, `EXROM`/`GAME`, Ultimax)
  - [x] Dual MOS 6526/6526A CIAs (timers, TOD, serial shift register, IRQ/NMI delays)
  - [x] Single-cycle PAL VIC-II (`viciisc`: badlines, BA stealing, raster splits, sprites, collisions)
  - [x] Pure-Blood 44.1 kHz MOS 6581/8580 SID synthesizer + WAV export
  - [x] Bidirectional 8×8 keyboard matrix, Joystick Ports 1 & 2, and `RESTORE` (`/NMI`)
  - [x] Interactive macOS SDL2 frontend (native menu bar, C64-font OSD, volume/mute, auto-warp) and deterministic headless CLI
- **Media & Storage**
  - [x] `.prg` loader (with BASIC `$0801` pointer fixups & auto-`RUN`)
  - [x] `.crt` cartridges (Normal 8K/16K/Ultimax, Ocean, C64GS, Magic Desk, Magic Desk 16, EasyFlash)
  - [x] Cycle-accurate 1541 disk drive with `.d64` support (35–42 tracks, real IEC bus & GCR rotation)
  - [ ] `.g64` flux/GCR disk images
  - [ ] 1571 / 1581 drives (`.d71` / `.d81`)
  - [ ] Writable `.d64` / EasyFlash save persistence
  - [ ] Tape images (`.tap` / `.t64`)
- **C64 Ultimate Hardware (`--ultimate`)**
  - [x] Runtime-programmable 16-color RGB palette (UCI `$51–$54` and `--palette <file.vpl>`)
  - [x] Turbo CPU up to 64 MHz (`$D030`, `$D031`, `$D07A`/`$D07B`, `$D0BC`, badline suppression, sub-cycle VIC color writes, real-time PHI2)
  - [x] Cycle-stealing 17xx/Ultimate REU (`$DF00–$DF0A`, 128 KB–16 MB, `$FF00` trigger, IRQ)
  - [x] Ultimate Command Interface (`$DF1C`/`$DE1C`, DOS filesystem & REU loader via `--uci-dir`, Control target)
  - [x] Dual SID stereo (`$D420` / configurable) & Ultimate Audio 8-voice DMA PCM sampler (`$DF20–$DFFF`)
- **u64x X Mode (`--ultimate-x`, opt-in with graceful fallback)**
  - [x] UCI Target `$58` (`'X'`) protocol (cleanly returns `80,NO SUCH TARGET` in Standard mode / real C64 Ultimate)
  - [x] 32 programmable active RGB colors (16 standard + 16 extended with auto nearest-color and developer-overridable fallbacks)
  - [x] 4 programmable sprite palettes (mapping pixel values `1..7` to any of the 32 colors)
  - [x] 126-byte enhanced sprite modes (`24×21` 3-color hires and `16×21` 7-color multicolor) bound to standard VIC sprite pointers (retaining 8 hardware sprites, raster multiplexing, X/Y expansion, priority, and standard 63-byte collision detection)
- **Planned / Future**
  - [ ] WebAssembly browser build
  - [ ] MCP server / JSON-RPC agent development interface
  - [ ] NTSC VIC-II timing model

See [TODO.md](TODO.md) for the ordered roadmap and [CHANGELOG.md](CHANGELOG.md) for completed milestones.

## Building & Running (macOS)

Requires [Blood](https://github.com/anomalyco/blood) (`v0.0.26`), Homebrew SDL2 (`brew install sdl2`), and your own locally supplied Commodore 64 ROM files (`basic`, `kernal`, `chargen`, plus `dos1541` for `.d64` disks):

```sh
blood build --release -o u64x

# Interactive macOS window + live SID audio (boots BASIC, .prg, .crt, or .d64)
./u64x --rom-dir /path/to/c64/roms [program.prg | cart.crt | disk.d64]

# Enable C64 Ultimate hardware extensions (64 MHz turbo regs, 16 MB REU, UCI, Dual SID $D420, Ultimate Audio)
./u64x --ultimate --rom-dir /path/to/c64/roms [program.prg | cart.crt | disk.d64]

# Enable opt-in u64x X mode (implies --ultimate; adds UCI Target $58 32-color & 126-byte enhanced sprites)
./u64x --ultimate-x --rom-dir /path/to/c64/roms [program.prg]

# Granular Ultimate overrides (or custom .vpl palette)
./u64x --reu 512 --sid2 D420 --turbo 16 --palette custom.vpl [program.prg]

# Headless deterministic run with typed input, screen dump, screenshot, and WAV
./u64x --headless --rom-dir /path/to/c64/roms \
  --type 'PRINT 6*7\n' --frames 120 --dump-screen --screenshot out.ppm --dump-audio out.wav
```

You can also set `U64X_ROM_DIR=/path/to/c64/roms` instead of passing `--rom-dir`.

**Interactive controls:** Available from the native macOS menu bar (`Machine`, `Input`, `Help`) or press **`Cmd+/`** for the on-screen C64 controls overlay. Joystick starts on **Port 2** (`--joy 2|1|off`), mapped to **Arrow keys + Option (`⌥`), Control (`⌃`), or Right Shift (`⇧`)** for Fire (`Space` stays on the C64 keyboard), and 1541 `.d64` disk loads auto-warp with a green bottom-right drive LED (`Machine → Auto-Warp on Disk Load`). `Cmd+J` / `F9` toggles Joystick On/Off (when Off, Arrow keys act as C64 cursor keys), `Cmd+Shift+J` / `Shift+F9` swaps Port 2 ↔ Port 1, `Cmd+2` / `Cmd+1` / `Cmd+0` select Port 2 / Port 1 / Keyboard directly, `Cmd+Backspace` / `F10` / `PageUp` triggers `RESTORE` (`/NMI`), `Cmd+R` / `F11` triggers hardware `/RESET`, `Cmd+W` / `F12` toggles warp speed, `Cmd+-` / `Cmd+=` / `Cmd+Shift+M` adjust volume or mute, and `Cmd+Q` quits.

## Repository Layout

- `package.blood` / `src/` — Blood implementation and black-box `*_tests.blood` suites.
- `c/sdl_host.c` — minimal C11 SDL2 video/input/audio host shim for macOS.
- `AGENTS.md` — working, testing, and documentation directives.
- `decisions/` — dated architectural and strategy decisions.
- `TODO.md` — ordered work queue and milestone roadmap.
- `CHANGELOG.md` — completed milestones and changes.

## License & ROMs

- License: **GPL-3.0-or-later** (see [LICENSE](LICENSE) and upstream credits in [THANKS.md](THANKS.md)).
- Copyrighted Commodore ROM images (BASIC, KERNAL, CHARGEN, drive ROMs) are **not** included in this repository and must be supplied locally.
