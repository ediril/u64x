# TODO

Ordered work queue for `u64x_sdk`. The first unchecked item is next.

**Implemented:** MIT-licensed independent workspace (`workspace.blood`, `package.blood`), `std64` Blood API surface, clean-room C99/6502 runtime (`runtime/u64x_rt.h`), `u64x.toml` manifest parser (`[hardware]` vs `[deployment]`), minimal Blood-subset → C99 transpiler with source diagnostics (`src/`), `SUBSET.md` + `docs/`, `examples/star_runner`, and `browser/` WebAssembly shell (see `CHANGELOG.md`).

## Active Milestones

- [ ] **SDK Milestone 1 — CLI workflow (`new`/`build`/`run`/`package`), asset fallback pipeline & AI agent skill**
  - Unified `new` / `build` / `run` / `package` workflow honoring `u64x.toml` (`[hardware]` vs `[deployment]`), including offline itch.io ZIP packaging (`index.html`, `u64x_web.js`, `u64x.wasm`, `game.prg`).
  - Common-artwork asset & fallback converter (generate 63-byte standard + 126-byte enhanced sprites, 4-color `8×8` tiles, and automatic palette reduction with developer overrides).
  - Memory consumption & performance build reports, plus a dedicated `skill/SKILL.md` for AI-assisted game development.
- [ ] **Amiga-benchmark single-scene showcases & incremental SDK expansion**
  - Build small single-scene prototypes in Blood (Turrican-inspired shooter, Shadow of the Beast-inspired parallax forest, Lotus-inspired raster racer, Kick Off II-inspired top-down pitch) running identically in Standard Ultimate and upgraded in Ultimate X.
  - Let real showcase needs drive SDK modules (REU-backed `128×128` tilemap scrolling, REU asset/dialogue paging, sprite animation/multiplexing, SID SFX, camera helpers, multi-file transpilation, inline 6502 assembly).
- [ ] **Additional 6502 C compiler backends (optional)**
  - Add permissive-runtime backend support (`cc65` zlib or `llvm-mos` Apache-2.0 with LLVM exception) alongside `oscar64` for developers shipping closed-source `.prg` releases.
