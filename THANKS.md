# Thanks & Credits

`u64x` stands on the shoulders of the projects and people below. Its core hardware emulation is ported incrementally from `TRX64`, which is itself a source-faithful Rust port of VICE.

## TRX64 (`Jondalar/TRX64`)

The primary porting reference for `u64x`'s cycle-accurate C64 and Ultimate hardware components is [TRX64](https://github.com/Jondalar/TRX64) by dkl (`Jondalar`), licensed under the **GNU General Public License version 3 or later (`GPL-3.0-or-later`)**.

`TRX64` untangles VICE's C macros and global machine state into structured, cycle-stepped modules (`crates/trx64-core`), providing both a clear reference for porting to Blood and an independent behavioral oracle for differential verification.

## VICE — the Versatile Commodore Emulator

`TRX64`'s emulation cores (the single-cycle 6510 CPU, `viciisc` single-cycle VIC-II, 6526 CIA, SID, REU, and drive/IEC subsystems) are a direct, source-faithful port of [VICE](https://vice-emu.sourceforge.io/), created and maintained by the VICE team and its contributors.

VICE is licensed under the **GNU General Public License version 2 or later (`GPL-2.0-or-later`)**. Following `TRX64`, `u64x` uses the "or later" permission and is distributed under **GPL-3.0-or-later** (see [LICENSE](LICENSE)). Deep gratitude to the VICE team for decades of meticulous, cycle-accurate Commodore emulation and documentation.

## Commodore 64 Ultimate & Technical Primary Sources

- **Gideon Zweijtzer / 1541 Ultimate & Commodore 64 Ultimate** — for the Ultimate hardware platform and specifications (REU, turbo CPU, programmable palette, Ultimate Audio, and UCI) that Standard mode targets.
- **Christian Bauer** ([*The MOS 6567/6569 Video Controller (VIC-II) and its Application in the Commodore 64*](https://ist.uwaterloo.ca/~schepers/MJK/ascii/VIC-Article.txt)), **Linus Åkesson** ([VIC-II timing chart](https://www.linusakesson.net/programming/vic-timing/)), and the broader C64 scene and hardware documenters whose cycle-level specifications and test suites make faithful emulation possible.

## ROMs & Third-Party Media

Copyrighted Commodore ROM images (BASIC, KERNAL, CHARGEN, drive ROMs), commercial disks, cartridges, and other third-party media are **not** included in this repository and are **not** covered by this project's license. Users must supply their own legally obtained copies locally.
