# u64x

> *Preserve the constraints that inspire creativity. Remove the ones that merely cause inconvenience.*

A cycle-accurate Commodore 64 and C64 Ultimate emulator in [Blood](https://github.com/anomalyco/blood), ported incrementally from [`Jondalar/TRX64`](https://github.com/Jondalar/TRX64) (itself a source-faithful Rust port of [VICE](https://vice-emu.sourceforge.io/)).

![u64x booting and running International Karate+ from a 1541 .d64 disk image](social/u64x-ik-plus-demo.gif)

- **Current focus** — faithful Commodore 64 and C64 Ultimate emulation (cycle-accurate stock C64 core plus Ultimate hardware extensions: programmable 16-color palette, turbo up to 64 MHz, REU, Ultimate Audio, and UCI).
- **Future (deferred)** — optional X-mode presentation enhancements with graceful fallback to stock C64 Ultimate hardware, shelved until C64 + Ultimate emulation works end to end.
- **Repository and CLI** — `u64x`.

## Status

Milestone 5 complete: playable cycle-accurate PAL Commodore 64 and C64 Ultimate emulator with 6510 CPU (`u64x.cpu`), dual 6526/6526A CIAs (`u64x.cia`), single-cycle VIC-II `viciisc` (`u64x.vic`), pure-Blood 44.1 kHz SID stereo audio (`u64x.sid`), bidirectional keyboard matrix + joysticks + `RESTORE` NMI (`u64x.input`), `.prg` loader (`u64x.prg`), `.crt` cartridges (`u64x.cart`: Normal 8K/16K/Ultimax, Ocean, C64GS, Magic Desk, Magic Desk 16, EasyFlash), cycle-accurate 1541 disk drive with `.d64` support (`u64x.iec`, `u64x.via`, `u64x.gcr`, `u64x.drive`), and C64 Ultimate hardware extensions (`--ultimate`: runtime-programmable 16-color RGB palette + `.vpl` loader, turbo CPU up to 64 MHz preserving real-time PHI2, 128 KB–16 MB REU in `u64x.reu`, UCI `$DF1C`/`$DE1C` with DOS & Control target handlers in `u64x.uci`, Dual SID stereo at `$D420`, and Ultimate Audio 8-voice DMA PCM sampler in `u64x.sampler`). See `TODO.md` for deferred optional work (X mode, additional drive formats, MCP, WebAssembly).

## Building & Running (macOS)

Requires [Blood](https://github.com/anomalyco/blood) (`v0.0.26`), Homebrew SDL2 (`brew install sdl2`), and your own locally supplied Commodore 64 ROM files (`basic`, `kernal`, `chargen`, plus `dos1541` for `.d64` disks):

```sh
blood build --release -o u64x

# Interactive macOS window + live SID audio (boots BASIC, .prg, .crt, or .d64)
./u64x --rom-dir /path/to/c64/roms [program.prg | cart.crt | disk.d64]

# Enable C64 Ultimate hardware extensions (64 MHz turbo regs, 16 MB REU, UCI, Dual SID $D420, Ultimate Audio)
./u64x --ultimate --rom-dir /path/to/c64/roms [program.prg | cart.crt | disk.d64]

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
