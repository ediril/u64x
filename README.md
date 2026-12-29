# u64x

> *Preserve the constraints that inspire creativity. Remove the ones that merely cause inconvenience.*

A cycle-accurate Commodore 64 Ultimate emulator in [Blood](https://github.com/anomalyco/blood), ported incrementally from [`Jondalar/TRX64`](https://github.com/Jondalar/TRX64) (itself a source-faithful Rust port of [VICE](https://vice-emu.sourceforge.io/)).

- **Current focus** — faithful Commodore 64 and C64 Ultimate emulation (cycle-accurate stock C64 core plus Ultimate hardware extensions: programmable 16-color palette, turbo up to 64 MHz, REU, Ultimate Audio, and UCI).
- **Future (deferred)** — optional X-mode presentation enhancements with graceful fallback to stock C64 Ultimate hardware, shelved until C64 + Ultimate emulation works end to end.
- **Repository and CLI** — `u64x`.

## Status

Milestone 2 complete: cycle-exact MOS 6510 CPU (`u64x.cpu`), dual 6526/6526A CIAs (`u64x.cia`), single-cycle PAL VIC-II `viciisc` with Colodore `384×272` RGBA rendering (`u64x.vic`), wired `C64Bus` (`u64x.bus`), host ROM loader (`u64x.rom`), and top-level `C64Machine` (`u64x`). Verified against Klaus Dormann's 6502 functional test, `SingleStepTests/65x02`, and headless cold boot of unmodified local Commodore ROMs to `READY.` with active jiffy clock, blinking cursor, and rendered blue BASIC screen. Next up: SID audio, keyboard/joystick, PRG loader, and `u64x` CLI / macOS window frontend in Milestone 3 (`TODO.md`).

## Repository Layout

- `package.blood` / `src/` — Blood implementation and black-box `*_tests.blood` suites.
- `AGENTS.md` — working, testing, and documentation directives.
- `decisions/` — dated architectural and strategy decisions.
- `TODO.md` — ordered work queue and milestone roadmap.
- `CHANGELOG.md` — completed milestones and changes.

## License & ROMs

- License: **GPL-3.0-or-later** (see [LICENSE](LICENSE) and upstream credits in [THANKS.md](THANKS.md)).
- Copyrighted Commodore ROM images (BASIC, KERNAL, CHARGEN, drive ROMs) are **not** included in this repository and must be supplied locally.
