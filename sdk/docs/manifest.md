# Project Manifest (`u64x.toml`)

Every SDK project declares its hardware targets and deployment formats in `u64x.toml`. **Hardware profiles** and **deployment formats** are intentionally separate: a browser bundle is a deployment environment that can emulate any of the three hardware profiles.

## Schema

```toml
[project]
name = "mygame"
version = "0.1.0"
entry = "src/main.blood"

[hardware]
development = "ultimatex"
supported = ["c64", "ultimate", "ultimatex"]

[deployment]
formats = ["prg", "browser"]

[browser]
hardware = "ultimatex"
distribution = "itch"
```

## Sections

### `[project]`
- `name` *(required)* — Project identifier used for output filenames.
- `version` *(optional, default `"0.1.0"`)* — Semantic version string.
- `entry` *(optional, default `"src/main.blood"`)* — Entry Blood source file containing `pub fn main()`.

### `[hardware]`
Valid hardware profiles:
- `"c64"` — Stock PAL Commodore 64 (1 MHz 6510, 16 colors, single SID, 63-byte sprites, 256 chars).
- `"ultimate"` — Standard C64 Ultimate (1–64 MHz turbo, 16 MB REU, UCI DOS/Control, programmable 16-color palette, Dual SID + 8-voice PCM).
- `"ultimatex"` — Opt-in Ultimate X (implies `"ultimate"`, adds UCI Target `$58`: 32 colors, 4 sprite palettes, 126-byte sprites, 1,024 4-color `8×8` tiles).

Fields:
- `development` *(default `"ultimatex"`)* — Profile used by default during development.
- `supported` *(default `[development]`)* — Profiles the project targets. By default, builds emit one lean, mode-specific `.prg` per target (`<name>-c64.prg`, `<name>-ultimate.prg`, `<name>-ultimatex.prg`) with compile-time stripping of unused code and art; an optional `--universal` build combines targets into one `.prg` using runtime probing (`std64.xmode_probe()`).

### `[deployment]`
Valid deployment formats:
- `"prg"` — Native Commodore 64 `.prg` executable.
- `"browser"` — Self-contained offline WebAssembly bundle (`index.html`, `u64x.wasm`, `u64x_web.js`, `game.prg`).

### `[browser]`
- `hardware` *(default `"ultimatex"`)* — Default hardware profile launched by the browser player (`"c64"`, `"ultimate"`, or `"ultimatex"`).
- `distribution` *(default `"itch"`)* — Target web distribution layout (`"itch"` produces an offline ZIP with zero external network dependencies).

## Validating a Manifest

```sh
u64x_sdk check-manifest u64x.toml
```
Invalid profile names, format names, or missing `[project] name` fail with `<path>:<line>: error: ...`. See [examples/star_runner/u64x.toml](../examples/star_runner/u64x.toml) for a working example.
