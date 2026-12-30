# U64X SDK Architecture & Licensing

- **Date:** 2026-12-29
- **Status:** Decided (revisable based on end-to-end proof-of-concept and showcase feedback)

## Decisions

1. **Repository independence & licensing (`sdk/`).**
   - Develop the SDK under `sdk/` inside `u64x`, structured as an independent Blood workspace/package (`sdk/package.blood`, zero dependency on emulator internals) so it can be spun off into its own repository cleanly later.
   - **Licensing split:**
     - `u64x` emulator core & host frontends: **GPL-3.0-or-later** (`LICENSE`).
     - `sdk/` (SDK libraries, transpiler, runtime headers, browser shell, examples, agent skill): **MIT** (`sdk/LICENSE`).
     - Developer-created games: developer's choice, subject to whichever 6502 C compiler runtime they link.
   - **Verified Oscar64 & `ultimate-uci-oscar64` licensing note (checked 2026-12-29):** Both `oscar64` (v1.32.273 `LICENSE` + `include/oscar64/crt.c`) and `xahmol/ultimate-uci-oscar64` are plain **GPL-3.0** with no runtime library exception. Therefore:
     - `sdk/runtime/` contains clean-room MIT-licensed C99/6502 headers (referencing hardware specs and `ultimate-uci-oscar64` only for protocol compatibility, never copying GPL code).
     - The transpiler emits clean, inspectable standard C99 with compiler-specific pragmas/attributes isolated in `sdk/runtime/u64x_rt.h`, keeping the C backend replaceable (`oscar64` initially; `llvm-mos` (Apache-2.0 with LLVM exception) or `cc65` (zlib) can be plugged in cleanly for non-GPL commercial C64 binaries).

2. **Valid Blood subset — no custom dialect, differential testing first.**
   - Game source files are valid Blood validated by `blood check` against `sdk/std64/` (so developers can also run native game-logic tests with `blood test` on the host).
   - A lightweight Blood-subset → C99 transpiler (`sdk/src/`) parses only the statically compilable 6502 subset (`sdk/SUBSET.md`) and emits clean, inspectable C with `file:line:col` diagnostics for unsupported constructs (`Vec`, closures, effects, floats, etc.).
   - Differential testing (native `blood test` vs transpiled `.prg` executed headlessly inside `u64x`) is a core invariant, especially for integer wrapping/overflow, signed arithmetic, casts, and array indexing.

3. **Separate `[hardware]` profiles from `[deployment]` targets (`u64x.toml`).**
   - Hardware profiles (`c64`, `ultimate`, `ultimatex`) define what machine capabilities a game targets (`development = "ultimatex"`, `supported = [...]`).
   - Deployment formats (`prg`, `browser`) define how it is packaged; the browser runner (`u64x.wasm`) can emulate any of the three hardware profiles (`[browser] hardware = "ultimatex"`).
   - Prefer a single `.prg` executable with runtime capability detection (UCI `$DF1D == $C9` + Target `$58`) for `ultimate` and `ultimatex`, with graceful fallback to standard 16-color / 63-byte sprites / standard tiles.

4. **Browser deployment via `u64x.wasm` + clean-room minimal boot stub.**
   - Compile `u64x`'s deterministic emulator core directly to `wasm32-unknown-unknown --emit cdylib` (`u64x.wasm`) via Blood's native WASM target + `wasm-ld` (`lld@19`).
   - Standalone SDK-compiled `.prg` games do **not** require copyrighted Commodore BASIC/KERNAL/CHARGEN ROMs to boot in the browser: `u64x.wasm` uses a minimal clean-room MIT/GPL-compatible boot stub (vector setup + cold-start jump to the loaded `.prg`'s `SYS` entry) paired with a clean-room 4 KB bitmap font (`CHARGEN`). Full original ROMs remain supported locally for third-party C64 software.
   - Package self-contained offline ZIPs suitable for itch.io (`index.html`, `u64x.wasm`, `u64x_web.js`, embedded `.prg`).
