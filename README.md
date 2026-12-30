# u64x

> *Preserve the constraints that inspire creativity. Remove the ones that merely cause inconvenience.*

A cycle-accurate Commodore 64, C64 Ultimate, and opt-in Ultimate X emulator in [Blood](https://github.com/anomalyco/blood), ported incrementally from [`Jondalar/TRX64`](https://github.com/Jondalar/TRX64) (itself a source-faithful Rust port of [VICE](https://vice-emu.sourceforge.io/)).

| Stock C64 (`./u64x ik_plus.d64`) | C64 Ultimate (`./u64x --ultimate geoultra64.crt`) |
| --- | --- |
| ![u64x booting and running International Karate+ from a 1541 .d64 disk image](social/u64x-ik-plus-demo.gif) | ![u64x booting and running GeoUltra graphical desktop in C64 Ultimate mode](social/u64x-geoultra-demo.gif) |

*Left: cycle-accurate 1541 disk load and gameplay in Stock C64 mode. Right: [GeoUltra](https://github.com/xahmol/geoultra) booting from Megabyter `.crt` into the 16 MB REU with 1351 mouse navigation, live Ultimate RGB theme switching, and the `gush` shell.*

## Features

`u64x` runs three layered hardware profiles on one cycle-accurate core. `--ultimate-x` is opt-in with mandatory graceful fallback so one unmodified `.prg` runs across all three modes and on real C64 Ultimate hardware. Blank cells indicate features not present in that mode or not yet implemented in `u64x` (including VICE `x64sc` features and planned roadmap items).

| Stock C64 (`./u64x star_runner.prg`) | Ultimate X (`./u64x --ultimate-x star_runner.prg`) |
| --- | --- |
| ![Star Runner running in Stock C64 mode](social/star-runner-c64.gif) | ![Star Runner running in Ultimate X mode](social/star-runner-ulx.gif) |

*Exact same 10 KB `.prg` binary and identical input running in Stock C64 mode (custom 2 KB RAM charset + 3-color multicolor sprites, also verified on VICE `x64sc`) vs. opt-in Ultimate X mode (32 colors, `16×21` 7-color sprites, `8×8` 4-color tiles).*

| Feature | C64 (default) | Ultimate (`--ultimate`) | Ultimate X (`--ultimate-x`) |
| --- | --- | --- | --- |
| **Launch** | `./u64x [media]` | `./u64x --ultimate [media]` | `./u64x --ultimate-x [media]` |
| **CPU** | 1 MHz cycle-exact MOS 6510 (all 256 opcodes, BCD, `JAM`) | 1–64 MHz turbo (`$D030`/`$D031`/`$D07A`–`$D07B`/`$D0BC`, badline suppression, real-time PHI2) | Same as Ultimate |
| **Memory & REU** | 64 KB RAM + PLA banking (`$0000`/`$0001`, `EXROM`/`GAME`, Ultimax) | + 16 MB cycle-stealing REU (`$DF00–$DF0A`, `$FF00` trigger, IRQ) | Same as Ultimate |
| **PAL VIC-II (`viciisc`)** | Cycle-exact 6569 (badlines, BA, raster splits, sprites, collisions) | + Sub-cycle color writes | Same as Ultimate |
| **NTSC / PAL-N / Drean VIC-II** | | | |
| **Dual 6526/6526A CIAs** | Timers, TOD, serial shift register, IRQ/NMI delays | Same as C64 | Same as C64 |
| **Audio (SID & PCM)** | Single 6581/8580 SID (`$D400`, mono, 44.1 kHz) | Dual SID stereo (`$D400` + `$D420`) + 8-voice REU DMA PCM sampler (`$DF20–$DFFF`) | Same as Ultimate |
| **Multi-SID (3–8 SIDs) & SFX Sound Expander / Sampler** | | | |
| **UCI (`$DF1C` / `$DE1C`)** | | DOS (`$01`/`$02` R/W + REU load/save via `--uci-dir`) + Control (`$04`) | + Target `$58` (`'X'`) |
| **Color palette** | 16 colors (Colodore, or `--palette <.vpl>`) | 16 programmable RGB colors (UCI `$51–$54`, per-scanline raster splits) | 32 programmable RGB colors (16 standard + 16 extended with auto/overridable `0..15` fallbacks, atomic bulk swap `$14`, per-scanline raster splits) |
| **Characters / tiles** | 256 chars (`8×8` 2-color hires / `4×8` 4-color multicolor) | Same as C64 | + X Tile Mode: 1,024 tiles (`8×8` 4-color, 16 bytes/tile), 8 tile palettes (`$FF` = live `$D021`), per-cell H/V flip & enable |
| **Sprite palettes** | Standard VIC registers (`$D025–$D02E`) | Same as C64 | + 4 programmable 7-color palettes (mapping pixels `1..7` into all 32 colors) |
| **Sprite formats** | 8 hardware sprites, 63-byte (`24×21` 1-color / `12×21` 3-color) | Same as C64 | + 126-byte enhanced (`24×21` 3-color hires / `16×21` 7-color multicolor) bound to standard sprite pointers |
| **Timing & collisions** | Cycle-accurate VIC-II (`$D01E`/`$D01F`, BA, `$D011`/`$D016` fine scroll, X/Y expand, multiplexing) | Same as C64 | Identical (always driven by base C64 chars & 63-byte sprites) |
| **X-mode game fallback** | Runs base 16-color / 63-byte path | Target `$58` returns `80,NO SUCH TARGET`; runs base path | Guest opts in via UCI Target `$58` (`X_CMD_ENABLE`) |
| **PRG executables (`.prg`)** | `$0801` BASIC pointer fixups & auto-`RUN` | ✅ | ✅ |
| **1541 disk drive (`.d64`, Drive 8)** | Cycle-accurate 6502 + dual VIAs, real IEC bus, 35–42 tracks (read-only) | ✅ | ✅ |
| **Multi-drive (Drives 8–11) & 1571 / 1581 / IEEE-488 / CMD drives** | | | |
| **Flux/GCR & extended disk formats (`.g64`, `.p64`, `.d71`, `.d81`, `.d80`, `.d82`)** | | | |
| **Writable disk & flash save persistence (`.d64`, EasyFlash, REU image)** | | | |
| **Cartridges (`.crt`) — core mappers** | Normal 8K/16K/Ultimax, Ocean, C64GS, Magic Desk, Magic Desk 16, EasyFlash, Megabyter | ✅ | ✅ |
| **Cartridges (`.crt`) — freezer & extra mappers (Action Replay, Retro Replay, Final Cartridge, Super Snapshot, GMod2/3, IDE64, MMC64/Replay, etc.)** | | | |
| **Datasette & tape formats (`.tap`, `.t64`, Tapecart)** | | | |
| **Keyboard, Joysticks & 1351 Mouse** | 8×8 keyboard matrix, Joystick Ports 1 & 2, 1351 proportional mouse (Port 1, `Cmd+G`), `RESTORE` (`/NMI`) | ✅ | ✅ |
| **NEOS mouse, paddles, lightpen, KoalaPad & USB gamepads** | | | |
| **Userport, RS-232, printer, MIDI & Ethernet (`RR-Net`/`TFE`)** | | | |
| **Other RAM expansions (`GeoRAM`, `RAMCart`, `DQBB`, `ISEPIC`, `Plus60K`/`256K`)** | | | |
| **macOS SDL2 app & headless CLI** | Native menu bar, C64-font OSD, volume/mute, auto-warp, PPM screenshots, WAV export | ✅ | ✅ |
| **CRT video filter / PAL emulation shader** | | | |
| **Save states / snapshots & history recording** | | | |
| **Built-in machine-language & remote/binary monitor** | | | |
| **WebAssembly browser build** | `u64x.wasm` (217 KB, clean-room boot stub, 50 Hz PAL Canvas + WebAudio) | ✅ | ✅ |
| **MCP server / JSON-RPC agent interface** | | | |

Individual hardware overrides (`--reu`, `--sid2`, `--turbo`, `--palette`, `--uci-dir`) can be combined with any mode. See [TODO.md](TODO.md) for the ordered roadmap and [CHANGELOG.md](CHANGELOG.md) for completed milestones.

## Building & Running (macOS)

Requires [Blood](https://github.com/anomalyco/blood) (`v0.0.26`), Homebrew SDL2 (`brew install sdl2`), and your own locally supplied Commodore 64 ROM files (`basic`, `kernal`, `chargen`, plus `dos1541` for `.d64` disks):

```sh
blood build --release -o u64x

# Stock C64, C64 Ultimate, or Ultimate X mode
./u64x --rom-dir /path/to/c64/roms [program.prg | cart.crt | disk.d64]
./u64x --ultimate --rom-dir /path/to/c64/roms [program.prg | cart.crt | disk.d64]
./u64x --ultimate-x --rom-dir /path/to/c64/roms [program.prg]

# Granular hardware overrides
./u64x --reu 512 --sid2 D420 --turbo 16 --palette custom.vpl [program.prg]

# Headless deterministic run with typed input, screen dump, screenshot, and WAV
./u64x --headless --rom-dir /path/to/c64/roms \
  --type 'PRINT 6*7\n' --frames 120 --dump-screen --screenshot out.ppm --dump-audio out.wav
```

You can also set `U64X_ROM_DIR=/path/to/c64/roms` instead of passing `--rom-dir`.

**Interactive controls:** Available from the native macOS menu bar (`Machine`, `Input`, `Help`) or press **`Cmd+/`** for the on-screen C64 controls overlay. Joystick starts on **Port 2** (`--joy 2|1|off`), mapped to **Arrow keys + Option (`⌥`), Control (`⌃`), or Right Shift (`⇧`)** for Fire (`Space` stays on the C64 keyboard), and 1541 `.d64` disk loads auto-warp with a green bottom-right drive LED (`Machine → Auto-Warp on Disk Load`). `Cmd+J` / `F9` toggles Joystick On/Off (when Off, Arrow keys act as C64 cursor keys), `Cmd+Shift+J` / `Shift+F9` swaps Port 2 ↔ Port 1, `Cmd+2` / `Cmd+1` / `Cmd+0` select Port 2 / Port 1 / Keyboard directly, `Cmd+G` toggles **1351 Mouse Capture (Port 1)** (for GeoUltra / GEOS / C64 OS), `Cmd+Backspace` / `F10` / `PageUp` triggers `RESTORE` (`/NMI`), `Cmd+R` / `F11` triggers hardware `/RESET`, `Cmd+W` / `F12` toggles warp speed, `Cmd+-` / `Cmd+=` / `Cmd+Shift+M` adjust volume or mute, and `Cmd+Q` quits.

## Repository Layout

- `package.blood` / `src/` — Blood emulator core, WebAssembly C-ABI exports (`src/wasm_api.blood`, `src/clean_roms.blood`), and black-box `*_tests.blood` suites.
- `c/sdl_host.c` — minimal C11 SDL2 video/input/audio host shim for macOS.
- `AGENTS.md` — working, testing, and documentation directives.
- `decisions/` — dated emulator architecture and porting decisions.
- `TODO.md` — unified ordered roadmap (emulator + SDK).
- `CHANGELOG.md` — completed emulator milestones and changes.
- `sdk/` — standalone MIT-licensed game SDK (temporarily co-located; see [sdk/README.md](sdk/README.md) for its own docs, roadmap, and license).

## License & ROMs

- License: **GPL-3.0-or-later** (see [LICENSE](LICENSE) and upstream credits in [THANKS.md](THANKS.md)).
- Copyrighted Commodore ROM images (BASIC, KERNAL, CHARGEN, drive ROMs) are **not** included in this repository and must be supplied locally.
