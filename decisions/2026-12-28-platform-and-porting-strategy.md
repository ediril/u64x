# Platform, Language, and Porting Strategy

- **Date:** 2026-12-28 (updated 2026-12-29: X mode implemented over UCI Target `$58`)
- **Status:** Decided (revisable if a hard toolchain blocker surfaces)

## Decisions

1. **Implementation language: Blood (`anomalyco/blood`).**
   - Build `u64x` in Blood on Apple Silicon macOS (macOS 15+, currently v0.0.26 pre-alpha).
   - **Why:** Blood combines no-GC native LLVM compilation, a WebAssembly target (aligning with future browser playability), explicit capability effects (`needs`/`provide` with no hidden globals—a strong fit for deterministic, headless-testable emulation), and sub-second incremental checks (`blood check` / `blood test`) suited to agent-driven differential testing. As a hobby project, gaining real-world experience with a new systems language is an explicit goal alongside building the emulator.
   - **Boundary / gate:** Because Blood is pre-alpha with no pre-1.0 backward-compatibility guarantee, Milestone 0 validates the toolchain, fixed-width arithmetic/bit-ops ergonomics, inner-loop cycle throughput (checking whether 64 MHz Ultimate turbo is feasible), and macOS audio/framebuffer or C FFI options before committing the full architecture.

2. **Primary porting reference: `Jondalar/TRX64` (incremental, behavior-preserving port).**
   - Port the core hardware components incrementally from [`Jondalar/TRX64`](https://github.com/Jondalar/TRX64) (`crates/trx64-core`), which is itself a source-faithful Rust port of [VICE](https://vice-emu.sourceforge.io/)'s cycle-accurate single-cycle C64 core (`mainc64cpu.c`, `viciisc/`, CIA, SID, REU, UCI, drives).
   - **Why:** `TRX64` has already untangled VICE's C preprocessor macros and multi-machine globals into typed, ownership-structured Rust modules, making Rust → Blood a much cleaner translation than C → Blood. It also gives us two independent behavioral oracles (`TRX64` and locally installed VICE `x64sc`) for cycle-by-cycle differential testing.
   - **Boundary:** Port only what each milestone needs, preserving behavior first before introducing extensions.

3. **Defer `UE2-C64U-Emulator` RISC-V firmware host layer.**
   - Do **not** port [`Jondalar/UE2-C64U-Emulator`](https://github.com/Jondalar/UE2-C64U-Emulator)'s `rv32` RISC-V CPU and board peripheral stack (`ue2-core`: flash, SD, USB, Wi-Fi, Ethernet RMII, Ultimate OS menu overlay) up front.
   - **Why:** Our goal is to run and develop C64 Ultimate software (in Standard and X mode)—not to emulate the Ultimate board's management SoC just to draw BIOS menus. `TRX64` already exposes the C64 + Ultimate hardware extensions (REU, UCI, turbo, audio/palette hooks). We can revisit the `UE2` firmware host layer only if real software requires the unmodified Ultimate OS firmware.

4. **License and copyrighted ROM policy.**
   - License `u64x` under **GPL-3.0-or-later**, preserving upstream copyright and attribution notices from `TRX64` (`GPL-3.0-or-later`) and `VICE` (`GPL-2.0-or-later`).
   - Copyrighted Commodore ROM images (BASIC, KERNAL, CHARGEN, drive ROMs) and commercial media are **never** committed to this repository; they are loaded from user-supplied local paths at runtime and test time.

5. **Modes, naming, and X-mode architecture (updated 2026-12-29).**
   - **Guiding principle:** *Preserve the constraints that inspire creativity. Remove the ones that merely cause inconvenience.*
   - **Repository and CLI:** `u64x`.
   - **Modes:** Three cleanly layered profiles sharing one deterministic core: stock C64 (default), Standard C64 Ultimate (`--ultimate`), and opt-in **X mode** (`--ultimate-x`, implies `--ultimate`).
   - **X-mode contract:** Exposed exclusively through **UCI Target `$58` (`'X'`)** so unmodified single-PRG games probe `$58` and receive `"80,NO SUCH TARGET"` on real C64 Ultimate hardware / Standard mode with zero register collisions. Provides 32 programmable active colors (16 standard + 16 extended with automatic nearest-color or developer-overridden `0..15` fallbacks), 4 programmable sprite palettes, and 126-byte enhanced sprite modes (`24×21` 3-color hires, `16×21` 7-color multicolor) bound by `(vic_bank, sprite_pointer)`. Timing, BA steals, raster multiplexing, X/Y expansion, priority, and `$D01E`/`$D01F` collisions remain driven exclusively by the standard 63-byte VIC-II pipeline so gameplay and state stay identical across Standard and X mode.
