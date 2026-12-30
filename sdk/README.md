# u64x SDK

> *Preserve the constraints that inspire creativity. Remove the ones that merely cause inconvenience.*

An independent, **MIT-licensed** game and application development SDK for writing **Commodore 64**, **C64 Ultimate**, and **Ultimate X** software in valid [Blood](https://github.com/anomalyco/blood). Write your game once, test its logic natively on your machine with `blood test`, and build a single `.prg` executable that degrades gracefully across stock C64, Standard C64 Ultimate, Ultimate X, and offline browser bundles (`u64x.wasm`).

## Prerequisites

- [Blood](https://github.com/anomalyco/blood) (`v0.0.26`)
- [Oscar64](https://github.com/drmortalwombat/oscar64) (`brew install oscar64`) — default 6502 C backend (replaceable; emitted C is standard C99)
- [u64x](https://github.com/ediril/u64x) — native emulator (and `lld@19` for building `u64x.wasm`)

## Quickstart (from inside `sdk/`)

### 1. Run native SDK & example tests
```sh
blood check
blood test
```
This type-checks `u64x_sdk`, `std64`, and `examples/star_runner` with Blood's own compiler and executes game-logic + differential arithmetic tests natively on the host.

### 2. Build `star_runner.prg`
```sh
mkdir -p /tmp/star_runner
blood build --release -o /tmp/star_runner/u64x_sdk
/tmp/star_runner/u64x_sdk check-manifest examples/star_runner/u64x.toml
/tmp/star_runner/u64x_sdk transpile examples/star_runner/src/main.blood -o /tmp/star_runner/star_runner.c
oscar64 -O2 -i=runtime -o=/tmp/star_runner/star_runner.prg /tmp/star_runner/star_runner.c
```

### 3. Run in native `u64x` (all three hardware profiles, same `.prg`)
```sh
# Ultimate X (32 colors, 3-color hires ship, 7-color gem, 4-color beveled walls)
u64x --ultimate-x /tmp/star_runner/star_runner.prg

# Standard C64 Ultimate (automatic 16-color / 63-byte sprite / C64 char fallback)
u64x --ultimate /tmp/star_runner/star_runner.prg

# Stock C64
u64x /tmp/star_runner/star_runner.prg
```

### 4. Run in a browser via `u64x.wasm` (zero Commodore ROMs required)
Copy `u64x.wasm`, `browser/index.html`, `browser/u64x_web.js`, and `star_runner.prg` (as `game.prg`) into a folder, serve it over HTTP (`python3 -m http.server 8080`), and open `http://localhost:8080`. See [docs/browser.md](docs/browser.md) for the full WebAssembly and itch.io guide.

## Documentation

- [SUBSET.md](SUBSET.md) — Supported 6502 Blood subset, arithmetic semantics, and rejected constructs.
- [docs/std64-api.md](docs/std64-api.md) — `std64` hardware & Ultimate X API reference (host stubs vs. 6502 runtime).
- [docs/manifest.md](docs/manifest.md) — `u64x.toml` manifest schema separating `[hardware]` profiles from `[deployment]` formats.
- [docs/browser.md](docs/browser.md) — WebAssembly browser shell (`u64x.wasm`), clean-room boot stub, and offline itch.io packaging.
- [TODO.md](TODO.md), [CHANGELOG.md](CHANGELOG.md), and [decisions/](decisions/) — Independent SDK roadmap, changelog, and architecture notes.

## Architecture

1. **Valid Blood, no custom dialect:** Game source imports `std64` and is validated by `blood check`, allowing native host unit tests (`blood test`) and differential verification against 6502 execution inside `u64x`.
2. **Statically compilable subset → inspectable C99:** `src/` transpiles the documented 6502 subset into clean, readable C99 with `file:line:col` source diagnostics.
3. **Replaceable 6502 backend:** Compiler-specific pragmas live strictly inside `runtime/u64x_rt.h`, keeping the C backend swappable (`oscar64` today; `cc65` or `llvm-mos` supported cleanly).
4. **Hardware profiles separate from deployment formats:** `[hardware]` (`c64`, `ultimate`, `ultimatex`) defines machine capabilities; `[deployment]` (`prg`, `browser`) defines distribution artifacts.

## Directory Layout

- `workspace.blood` / `package.blood` — Independent Blood workspace and `u64x_sdk` CLI manifest.
- `src/` — Blood-subset lexer, C99 transpiler, `u64x.toml` manifest parser, and unit tests.
- `std64/` — Blood API package imported by games (`blood check` / `blood test`).
- `runtime/` — Clean-room MIT-licensed C99/6502 hardware runtime (`u64x_rt.h`).
- `browser/` — Minimal HTML5 Canvas + WebAudio + keyboard player for `u64x.wasm`.
- `examples/star_runner/` — Playable end-to-end example with animated sprites, keyboard/joystick input, tile arena, collision scoring, differential checksum, and Standard/Ultimate X fallback.
- `docs/` — Standalone SDK documentation.

## Licensing

- Everything in this SDK (`src/`, `std64/`, `runtime/`, `browser/`, `examples/`, `docs/`) is licensed under the **MIT License** ([LICENSE](LICENSE)).
- Developer-created games may use any license the author chooses, subject to the license of the linked 6502 C compiler runtime.
- **Oscar64 runtime note:** `oscar64` (v1.32.273) and its bundled `crt.c` runtime are licensed under **GPL-3.0** without a runtime library exception. Distributing `.prg` binaries linked against Oscar64's default `crt.c` carries GPL-3.0 obligations; use a permissively licensed backend (`cc65` under zlib or `llvm-mos` under Apache-2.0 with LLVM exception) if you need closed-source commercial `.prg` builds.
