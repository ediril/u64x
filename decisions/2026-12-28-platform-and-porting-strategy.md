# Platform, Language, and Porting Strategy

- **Date:** 2026-12-28
- **Status:** Decided (revisable if Milestone 0 spike reveals a hard toolchain blocker)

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

5. **Modes, naming, and X-mode design rules.**
   - **Guiding principle:** *Preserve the constraints that inspire creativity. Remove the ones that merely cause inconvenience.*
   - **Repository and CLI:** `u64x`.
   - **Modes:** Two user-facing modes sharing one deterministic hardware core:
     - **Standard mode** — faithful C64 Ultimate emulation (cycle-accurate stock C64 core plus Ultimate hardware capabilities used by software: turbo up to 64 MHz, REU, runtime-programmable 16-color palette, Ultimate Audio, UCI).
     - **X mode** — optional enhancements with graceful fallback layered on top of Standard mode.
   - **Graceful degradation is mandatory for X mode:** a single PRG runs identically in gameplay, game state, and save files in both Standard mode (and on real C64 Ultimate hardware) and X mode. Every X-mode addition must obey six rules:
     1. Standard mode remains faithful to C64 Ultimate hardware.
     2. X mode is opt-in.
     3. Every enhanced feature has a defined fallback.
     4. Developers can override automatically generated fallbacks.
     5. Gameplay and game state remain independent of visual enhancements.
     6. Existing C64 and Ultimate software remains unaffected.
   - X mode starts focused on opt-in presentation enhancements: 32 programmable active colors (with 16-color fallbacks), 8 hardware sprites (retaining raster multiplexing, original collision detection, and original expansion; no blitter, flipping, rotation, or arbitrary scaling), 4 programmable sprite palettes, and 126-byte enhanced sprite modes (`24×21` 3-color hires and `16×21` 7-color multicolor) stored separately from the base 63-byte sprite data and substituted when X mode is enabled.
   - Do not over-specify X mode upfront: let real games and apps drive any further X extensions.
