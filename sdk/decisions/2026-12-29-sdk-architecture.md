# U64X SDK Architecture & Licensing

- **Date:** 2026-12-29 (updated 2026-12-30)
- **Status:** Decided (revisable based on end-to-end proof-of-concept and showcase feedback)

## Decisions

1. **Repository independence & licensing.**
   - Maintain `u64x_sdk` as an independent MIT-licensed Blood workspace (`workspace.blood`, `package.blood`, zero dependency on emulator internals) so it can be split into its own repository cleanly at any time.
   - **Licensing split:**
     - `u64x` emulator core & host frontends: **GPL-3.0-or-later**.
     - `u64x_sdk` (SDK libraries, transpiler, runtime headers, browser shell, examples, docs, agent skill): **MIT** (`LICENSE`).
     - Developer-created games: developer's choice, subject to whichever 6502 C compiler runtime they link.
   - **Verified Oscar64 & `ultimate-uci-oscar64` licensing note (checked 2026-12-29):** Both `oscar64` (v1.32.273 `LICENSE` + `include/oscar64/crt.c`) and `xahmol/ultimate-uci-oscar64` are plain **GPL-3.0** with no runtime library exception. Therefore:
     - `runtime/` contains clean-room MIT-licensed C99/6502 headers (referencing hardware specs and `ultimate-uci-oscar64` only for protocol compatibility, never copying GPL code).
     - The transpiler emits clean, inspectable standard C99 with compiler-specific pragmas/attributes isolated in `runtime/u64x_rt.h`, keeping the C backend replaceable (`oscar64` initially; `llvm-mos` (Apache-2.0 with LLVM exception) or `cc65` (zlib) can be plugged in cleanly for non-GPL commercial C64 binaries).

2. **Valid Blood subset — no custom dialect, differential testing first.**
   - Game source files are valid Blood validated by `blood check` against `std64/` (so developers can also run native game-logic tests with `blood test` on the host).
   - A lightweight Blood-subset → C99 transpiler (`src/`) parses only the statically compilable 6502 subset (`SUBSET.md`) and emits clean, inspectable C with `file:line:col` diagnostics for unsupported constructs (`Vec`, closures, effects, floats, etc.).
   - Differential testing (native `blood test` vs transpiled `.prg` executed headlessly inside `u64x` and `u64x.wasm`) is a core invariant, especially for integer wrapping/overflow, signed arithmetic, casts, and array indexing.

3. **Separate `[hardware]` profiles from `[deployment]` targets (`u64x.toml`), with per-target builds by default (updated 2026-12-30).**
   - Hardware profiles (`c64`, `ultimate`, `ultimatex`) define what machine capabilities a game targets (`development = "ultimatex"`, `supported = [...]`).
   - Deployment formats (`prg`, `browser`) define how it is packaged; the browser runner (`u64x.wasm`) can emulate any of the three hardware profiles (`[browser] hardware = "ultimatex"`).
   - **Per-target builds by default:** Write the game once in Blood with common artwork, and compile one lean, mode-specific `.prg` per target (`game-c64.prg`, `game-ultimate.prg`, `game-ultimatex.prg`, plus `browser` packaging the `.prg` for `[browser] hardware`). Compile-time target flags strip unused UCI code and unused art/tile assets so stock C64 and Standard Ultimate never pay a 64 KB RAM tax for Ultimate X data (and vice versa).
   - **Optional `--universal` build:** Retain runtime `xmode_probe()` single-PRG builds as an explicit opt-in for small games, REU/disk-streamed Ultimate+Ultimate X games, or browser demos that want live mode-switching buttons.

4. **Browser deployment via `u64x.wasm` + clean-room minimal boot stub.**
   - Bundle the compiled `u64x.wasm` emulator with `browser/index.html`, `browser/u64x_web.js`, and the generated `.prg` into a self-contained offline ZIP suitable for itch.io.
   - Standalone SDK-compiled `.prg` games boot through `u64x.wasm`'s clean-room minimal boot stub and clean-room 4 KB bitmap font, requiring zero copyrighted Commodore ROM images.
