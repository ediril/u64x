# u64x

> *Preserve the constraints that inspire creativity. Remove the ones that merely cause inconvenience.*

A cycle-accurate Commodore 64 Ultimate emulator in [Blood](https://github.com/anomalyco/blood), ported incrementally from [`Jondalar/TRX64`](https://github.com/Jondalar/TRX64) (itself a source-faithful Rust port of [VICE](https://vice-emu.sourceforge.io/)).

- **Current focus** — faithful Commodore 64 and C64 Ultimate emulation (cycle-accurate stock C64 core plus Ultimate hardware extensions: programmable 16-color palette, turbo up to 64 MHz, REU, Ultimate Audio, and UCI).
- **Future (deferred)** — optional X-mode presentation enhancements with graceful fallback to stock C64 Ultimate hardware, shelved until C64 + Ultimate emulation works end to end.
- **Repository and CLI** — `u64x`.

## Status

Milestone 1 complete: cycle-exact MOS 6510 CPU core (`u64x.cpu`), `CpuBus` trait and C64 PLA memory bus (`u64x.bus`), and host ROM loader (`u64x.rom`), verified against Klaus Dormann's 6502 functional test and `SingleStepTests/65x02`. Next up: dual 6526 CIAs and single-cycle VIC-II (`viciisc`) in Milestone 2 (`TODO.md`).

## Repository Layout

- `package.blood` / `src/` — Blood implementation and black-box `*_tests.blood` suites.
- `AGENTS.md` — working, testing, and documentation directives.
- `decisions/` — dated architectural and strategy decisions.
- `TODO.md` — ordered work queue and milestone roadmap.
- `CHANGELOG.md` — completed milestones and changes.

## License & ROMs

- License: **GPL-3.0-or-later** (see [LICENSE](LICENSE) and upstream credits in [THANKS.md](THANKS.md)).
- Copyrighted Commodore ROM images (BASIC, KERNAL, CHARGEN, drive ROMs) are **not** included in this repository and must be supplied locally.
