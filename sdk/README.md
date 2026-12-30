# u64x SDK

An independent, MIT-licensed game and application SDK for writing **Commodore 64**, **C64 Ultimate**, and **Ultimate X** software in valid [Blood](https://github.com/anomalyco/blood), targeting both native 6502 `.prg` executables and offline browser bundles (`u64x.wasm`).

## Architecture

1. **Valid Blood, no custom dialect:** Game code is validated directly by `blood check` against `sdk/std64/` and its game logic can be unit-tested natively with `blood test`.
2. **Statically compilable subset → clean C99:** `sdk/src/` transpiles the documented 6502 Blood subset ([SUBSET.md](SUBSET.md)) into inspectable standard C99 with `file:line:col` diagnostics.
3. **Replaceable 6502 C backend:** Currently compiles via `oscar64` (`brew install oscar64`), with compiler-specific pragmas isolated in `sdk/runtime/u64x_rt.h` so `cc65` or `llvm-mos` can be plugged in cleanly.
4. **Hardware profiles vs. deployment formats (`u64x.toml`):**
   - `[hardware]`: `c64`, `ultimate`, `ultimatex` (single `.prg` with runtime capability probing for `ultimate` + `ultimatex`).
   - `[deployment]`: `prg`, `browser` (offline WebAssembly bundle running `u64x.wasm` + clean-room boot stub with zero copyrighted ROMs).

## Licensing

- Everything under `sdk/` (`std64/`, `runtime/`, transpiler, examples, browser shell, docs) is licensed under the **MIT License** ([LICENSE](LICENSE)).
- **6502 backend runtime note:** `oscar64` (v1.32.273) and its bundled `crt.c` runtime are licensed under **GPL-3.0** without a runtime library exception. Games compiled with `oscar64`'s default `crt.c` are subject to GPL-3.0 terms when distributed; keep this in mind when choosing a backend for closed-source releases.

## Directory Layout

- `package.blood` / `src/` — Blood-subset → C99 transpiler, manifest parser, and build CLI (`u64x_sdk`).
- `std64/` — Blood API package imported by games (`blood check` / `blood test`).
- `runtime/` — Clean-room MIT-licensed C99/6502 runtime headers (`u64x_rt.h`).
- `browser/` — Minimal HTML5 Canvas + WebAudio + keyboard shell for `u64x.wasm`.
- `examples/` — Minimal runnable examples (starting with `star_runner`).
- `SUBSET.md` — Specification of the supported 6502 Blood subset.
