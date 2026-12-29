# u64x

> *Preserve the constraints that inspire creativity. Remove the ones that merely cause inconvenience.*

A cycle-accurate Commodore 64 Ultimate emulator in [Blood](https://github.com/anomalyco/blood), ported incrementally from [`Jondalar/TRX64`](https://github.com/Jondalar/TRX64) (itself a source-faithful Rust port of [VICE](https://vice-emu.sourceforge.io/)).

- **Standard mode** — faithful C64 Ultimate emulation (stock C64 core plus Ultimate hardware extensions such as programmable 16-color palette, turbo up to 64 MHz, REU, Ultimate Audio, and UCI).
- **X mode** — optional enhancements with graceful fallback (32 active colors, 8 hardware sprites with 4 programmable palettes and 126-byte 3-color/7-color modes), so a single PRG runs identically on stock C64 Ultimate hardware.
- **Repository and CLI** — `u64x`.

## Status

Early setup and planning. No emulator code has been implemented yet; work starts with a Blood toolchain and performance spike (`TODO.md`).

## Repository Layout

- `AGENTS.md` — working, testing, and documentation directives.
- `decisions/` — dated architectural and strategy decisions.
- `TODO.md` — ordered work queue and milestone roadmap.
- `CHANGELOG.md` — completed milestones and changes (created once work lands).

## License & ROMs

- Intended license: **GPL-3.0-or-later** (inheriting from `TRX64` and `VICE`; `LICENSE` and `THANKS.md` will be added in Milestone 0).
- Copyrighted Commodore ROM images (BASIC, KERNAL, CHARGEN, drive ROMs) are **not** included in this repository and must be supplied locally.
