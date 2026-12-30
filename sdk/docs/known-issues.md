# Known Issues, Trade-Offs & Game-Dev Friction

Practical shortcomings and engineering notes observed while building `u64x_sdk` and the first playable game (`examples/star_runner`), separated into **(A) challenges inherent to Commodore 64 / C64 Ultimate development** vs. **(B) challenges introduced by our own U64X / Blood SDK design choices**.

---

## A. Inherent to C64 & C64 Ultimate Development

These exist regardless of whether you write a game in 6502 assembly, C (Oscar64 / cc65 / llvm-mos), or Blood:

1. **64 KB memory map & VIC-II bank collisions:**
   - VIC-II sprite pointers (`$07F8–$07FF`) and screen/charset buffers share the 64 KB address space with program code and stack. Placing sprite blocks at `$2000` (as `star_runner` does at ~3.5 KB) works for tiny programs, but once compiled code + data grows past ~6 KB, naive sprite copies silently overwrite program memory unless the linker reserves VIC regions explicitly (e.g., moving the VIC bank to `$C000–$FFFF` or `$4000–$7FFF`).
2. **Raster IRQ timing, split screens, and 8-sprite multiplexing:**
   - Polling `$D012` for VBlank works for simple arcade loops, but multi-band parallax, per-scanline palette splits, fixed HUDs over scrolling playfields, and >8 sprites on screen require cycle-aware raster IRQ handlers (`$D011`/`$D012`/`$D019`/`$D01A`) and a sprite multiplexer.
3. **SID hardware subtleties & 3-voice sharing:**
   - On a real MOS 6581/8580 SID, pulse waveform (`$40`) with pulse width `$000` (`$D402`/`$D403` left at reset `0`) produces 0% duty cycle (complete silence). Real games also need a per-frame envelope/pitch-sweep SFX driver and voice arbitration when combining background SID music with sound effects.
4. **Large asset streaming via REU DMA & turbo management:**
   - Substantial 2D games (16 KB tilesets, large maps, pre-scaled frames) exceed contiguous 64 KB RAM and rely on REU DMA (`$DF00–$DF0A`) and/or Ultimate turbo (`$D031`) to stream assets per frame.
5. **Oscar64 compiler & runtime caveats (6502 C backend):**
   - **License:** Oscar64 (`v1.32.273`) and its bundled `crt.c` runtime are plain **GPL-3.0** with no runtime library exception; distributing `.prg`s linked with Oscar64's default `crt.c` carries GPL-3.0 obligations. (Mitigation: emitted C99 stays backend-portable so `cc65` [zlib] or `llvm-mos` [Apache-2.0 with LLVM exception] can be plugged in.)
   - **Optimizer MMIO gotcha:** Under `-O2`, Oscar64 eliminated `(void)`-cast reads of `volatile` MMIO registers (hanging UCI polling loops until reads were assigned to a `static volatile uint8_t` sink).
   - **C99 return syntax:** Oscar64 rejects `return { .field = ... };` directly; struct literal returns must go through a named local (`Type _ret = { ... }; return _ret;`).

---

## B. Introduced by Our U64X & Blood SDK Choices

These stem specifically from choosing Blood as the game language, designing dual-mode Standard + Ultimate X fallback, and targeting zero-ROM `u64x.wasm` browser deployment:

1. **Blood as the 6502 game language:**
   - **No compiler AST export:** Blood `v0.0.26` validates types/ownership via `blood check` but does not export a parsed AST (`--emit ir` is LLVM IR), so `u64x_sdk` maintains a lightweight recursive-descent parser in `src/transpile.blood`. New subset conveniences (multi-file imports, method syntax `T.method`, inclusive ranges `0..=N`, `match` expressions, `const` bitmask folding, inline 6502 `asm`) must be added explicitly to `transpile.blood`.
   - **No compile-time ASCII → screen-code strings yet:** HUD text currently requires raw C64 screen-code arrays (`[19u8, 20u8, ...]`) instead of `std64.print(col, row, "SCORE:", color)`.
   - **Single-file transpilation:** Games are currently transpiled from one `.blood` file; multi-module game projects (`assets.blood`, `player.blood`, `level.blood`) are not linked together yet.
   - **Struct pointer indirection on 1 MHz C64:** Passing `mut g: GameState` by pointer keeps game logic pure and directly testable in native `blood test` (since Blood has no mutable globals), but on 1 MHz stock C64 Oscar64 emits slightly larger `(zp),Y` indirect accesses than flat C static globals.
2. **Dual Standard + Ultimate X graceful degradation model:**
   - **Manual dual artwork authoring:** Today, 63-byte Standard sprites and 126-byte Ultimate X sprites (and fallback chars vs. 4-color `8×8` tiles) are hand-encoded byte arrays kept in sync manually. A PNG/sheet asset converter with automatic palette/bit-depth reduction and developer fallback overrides is essential before building larger showcases.
   - **Dual API call sites:** Game code currently calls both Standard and X-mode functions (`screen_put` + `xmode_set_tile_cell`, `sprite_copy_63` + `xmode_bind_sprite`); unified higher-level `std64` wrappers should hide that duplication once startup has probed X mode.
   - **Thin `std64` surface so far:** Raster IRQ hooks, per-scanline palette splits, REU bulk tile/sprite/map transfers, sprite multiplexing, and Ultimate turbo control exist in the emulator but are not yet wrapped in `std64`.
3. **Browser (`u64x.wasm`) & zero-ROM deployment choices:**
   - **External `wasm-ld`:** Blood `v0.0.26` requires installing `lld@19` separately (`BLOOD_WASM_LD=.../wasm-ld`) to link `u64x.wasm`.
   - **64 MHz turbo / 8-voice PCM in WASM unbenchmarked:** 1 MHz PAL execution in Chrome runs at ~2.8 ms/frame (~350 max fps, 217 KB binary), but heavy 48–64 MHz Ultimate turbo workloads have not yet been profiled in WASM.
   - **Basic WebAudio queueing:** `browser/u64x_web.js` queues `AudioBufferSourceNode` buffers rather than using an `AudioWorklet` ring buffer; good for SFX, likely needs `AudioWorklet` for continuous glitch-free music.
   - **Clean-room boot stub scope:** Boots hardware-direct SDK `.prg`s with zero Commodore ROMs, but does not provide Commodore BASIC/KERNAL calls (`$FFD2`, `$FFE4`, etc.).
   - **Partial browser input:** `u64x_web.js` maps `WASD`, Arrow keys, and `Space`, not yet the full 64-key C64 keyboard matrix or browser Gamepad API.
4. **SDK developer workflow:**
   - Building and running currently takes separate manual commands (`blood build`, `u64x_sdk transpile`, `oscar64`, `u64x` / `http.server`) with no automated RAM/cycle report or one-command `build`/`run`/`package` CLI yet (planned for SDK Milestone 1).
