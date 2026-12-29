# Changelog

All notable completed milestones and changes to `u64x` are recorded here.

## Unreleased

### Milestone 1 — Cycle-stepped 6510 CPU & C64 memory bus (2026-12-29)
- Initialized the `u64x` Blood package (`package.blood`) with `.blood/` and build artifact ignores in `.gitignore`.
- Ported `TRX64`'s production VICE `x64sc` single-cycle MOS 6510 CPU core into `src/cpu6510.blood` and `src/int_status.blood` (`u64x.cpu`): all 256 opcodes (documented, undocumented/illegal, binary and NMOS BCD `ADC`/`SBC`, `SHX`/`SHY`/`SHA`/`SHS`/`ANE`/`LXA`, `JAM`), exact per-cycle `clk_inc` and `check_ba` hooks, and VICE `OPINFO` + 5-source `IntStatus` interrupt delay pipelines. Fixed `TRX64`'s missing `pending_ind_addr` assignment in `(zp,X)` illegal RMW opcodes (`$03`, `$23`, `$43`, `$63`, `$C3`, `$E3`) so write-back targets the resolved effective address.
- Added the static-dispatch `CpuBus` trait (`src/bus.blood`), `C64Bus` (`src/c64_bus.blood`) with 64 KB RAM, BASIC/KERNAL/CHARGEN ROM slots, `$D000-$DFFF` I/O window backing store, `$0000`/`$0001` CPU port pull-up/input-mode semantics, and the 32-entry VICE PLA `MemConfig` table, plus host ROM file loader `src/rom.blood` (`needs { std.sys.Fs }`).
- Added black-box unit and integration tests (`src/cpu6510_tests.blood`, `src/c64_bus_tests.blood`) covering instructions, flags, addressing modes, page crossings, dummy reads/writes, illegals, PLA banking, ROM loading via `MemFs`, BA cycle-stealing, `CLI`/`SEI`/`BRK`/NMI edge timing, and `@budget(max_heap_allocs: 0)` hot-loop verification.
- Verified against Klaus Dormann's `6502_functional_test.bin` (passed `$3469` in 30,646,177 instructions / 96,241,367 cycles at ~284 MHz) and 4,880 non-JAM cycle-exact `SingleStepTests/65x02` (`6502/v1`) hardware vectors across all 244 non-JAM opcodes (4,877/4,880 passed with 100% cycle/RAM/register parity on 243/244 opcodes; the 3 diffs are on unstable `ANE` `$8B` where VICE/C64 uses `0xEF` vs. generic 6502 `0xEE`).

### Milestone 0 — Blood toolchain & `TRX64` baseline spike (2026-12-29)
- Installed Blood `v0.0.26` on Apple Silicon macOS and verified `blood check`, `blood test`, `blood run`, and `blood build --release --opt 3`.
- Added verbatim GPL-3.0 `LICENSE` and upstream credits in `THANKS.md` (`TRX64`, `VICE`, C64 Ultimate / technical primary sources).
- Completed an isolated Blood spike validating `@overflow(wrap)` `u8`/`u16` arithmetic, bit ops, `[u8; 65536]` vs. `Vec<u8>`, generic static trait dispatch, explicit `needs`/`provide` effects, zero-allocation `@budget(max_heap_allocs: 0)`, ~318–334 MHz synthetic 6510+PLA cycle throughput (~5× headroom over 64 MHz turbo), `wasm32-wasip1` compilation, and macOS SDL2 C FFI.
- Inspected `TRX64`'s `c64_6510core.rs`, `cpu.rs`, `tables.rs`, `full_sc.rs`, and `full.rs` and agreed to port the production VICE-faithful `c64_6510core.rs` + PLA bus directly for Milestone 1, deferring X mode until C64 + Ultimate emulation works end to end.
