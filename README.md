# ultimate-emu

A cycle-accurate Commodore 64, C64 Ultimate, and experimental **Ultimate X** emulator written in [Blood](https://github.com/anomalyco/blood), ported incrementally from [`Jondalar/TRX64`](https://github.com/Jondalar/TRX64) (itself a source-faithful Rust port of [VICE](https://vice-emu.sourceforge.io/)).

## Status

Early setup and planning. No emulator code has been implemented yet; work starts with a Blood toolchain and performance spike (`TODO.md`).

## Target Machine Profiles

- **C64:** Cycle-accurate stock Commodore 64 reference.
- **C64 Ultimate:** C64 plus Ultimate hardware extensions (programmable 16-color palette, turbo up to 64 MHz, REU, Ultimate Audio, UCI).
- **Ultimate X:** Opt-in presentation enhancements (32 active colors, 8 hardware sprites with 4 programmable palettes and 126-byte 3-color/7-color modes) designed to degrade gracefully so a single PRG runs identically on stock C64 Ultimate hardware.

## Repository Layout

- `AGENTS.md` — working, testing, and documentation directives.
- `decisions/` — dated architectural and strategy decisions.
- `TODO.md` — ordered work queue and milestone roadmap.
- `CHANGELOG.md` — completed milestones and changes (created once work lands).

## License & ROMs

- Intended license: **GPL-3.0-or-later** (inheriting from `TRX64` and `VICE`; `LICENSE` and `THANKS.md` will be added in Milestone 0).
- Copyrighted Commodore ROM images (BASIC, KERNAL, CHARGEN, drive ROMs) are **not** included in this repository and must be supplied locally.
