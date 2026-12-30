# `std64` API Reference

Games import `std64` (defined in `std64/src/std64.blood`). During `blood check` and native `blood test`, `std64` provides typed no-op/default stubs so pure game-logic functions can be tested directly on the host. When transpiled to C99, every `std64.<name>` call maps 1:1 to `std64_<name>` in `runtime/u64x_rt.h`, and every `std64.<CONST>` maps to `STD64_<CONST>`.

## Constants

- **Input bitmask (`read_input()`):**
  - `INPUT_UP` (`0x01`), `INPUT_DOWN` (`0x02`), `INPUT_LEFT` (`0x04`), `INPUT_RIGHT` (`0x08`), `INPUT_FIRE` (`0x10`)
- **Standard C64 colors (`0..15`):**
  - `COL_BLACK` (`0`), `COL_WHITE` (`1`), `COL_RED` (`2`), `COL_CYAN` (`3`), `COL_PURPLE` (`4`), `COL_GREEN` (`5`), `COL_BLUE` (`6`), `COL_YELLOW` (`7`), `COL_ORANGE` (`8`), `COL_BROWN` (`9`), `COL_LIGHT_RED` (`10`), `COL_DARK_GREY` (`11`), `COL_GREY` (`12`), `COL_LIGHT_GREEN` (`13`), `COL_LIGHT_BLUE` (`14`), `COL_LIGHT_GREY` (`15`)
- **VIC-II bank:**
  - `VIC_BANK` (`2` — active bank `$8000–$BFFF` configured by `screen_init`, leaving `$0801–$7FFF` collision-free for code/data with screen at `$8000`, sprites at `$8400–$8FFF`/`$A000–$BFFF`, and hardware CHARGEN at `$9000`)
- **Ultimate X constants:**
  - `SPR_MODE_HIRES_3COLOR` (`1` — `24×21` 2 bpp, 126 bytes)
  - `SPR_MODE_MULTICOLOR_7COLOR` (`2` — `16×21` 3 bpp, 126 bytes)
  - `TILE_COLOR_BG` (`0xFF` — pass-through to live VIC-II `$D021` background color)
  - `TILE_ATTR_HFLIP` (`0x2000`), `TILE_ATTR_VFLIP` (`0x4000`), `TILE_ATTR_ENABLE` (`0x8000`)

## Memory, Screen, Timing & Input

| Function | Behavior on 6502 (`runtime/u64x_rt.h`) |
| --- | --- |
| `poke(addr: u16, val: u8)` | Volatile write to 6510 address `addr`. |
| `peek(addr: u16) -> u8` | Volatile read from 6510 address `addr`. |
| `screen_init(border: u8, bg: u8)` | Disables IRQs (`SEI`), sets `$01=$36` (RAM + I/O + KERNAL/stub), selects VIC Bank 2 (`$8000–$BFFF`), configures 40×25 screen at `$8000`, CHARGEN mirror at `$9000`, disables sprites, sets border/bg colors and SID volume. |
| `screen_clear(ch: u8, color: u8)` | Fills all 1,000 cells of `$8000` and `$D800`. |
| `screen_put(col: u8, row: u8, ch: u8, color: u8)` | Writes screen code `ch` and color `color` at `(col, row)`. |
| `charset_init_ram()` | Copies glyphs `0..63` from hardware CHARGEN ROM (`$D000`) into VIC Bank 2 RAM (`$A000–$A7FF`) and selects it via `$D018=$08`, leaving codes `64..255` free for 192 custom C64 `8×8` tiles. |
| `charset_set_glyph(ch: u8, data: [u8])` | Writes 8 bytes of 1 bpp glyph pixels to custom RAM charset code `ch` (`$A000 + ch * 8`). |
| `set_border(color: u8)` / `set_bg(color: u8)` | Writes `$D020` / `$D021`. |
| `wait_vblank()` | Synchronizes to PAL raster line 250 (`$D012`) for steady 50 Hz frame pacing. |
| `read_input() -> u8` | Polls CIA1 Port 2 joystick (`$DC00`) OR keyboard matrix (`W`/`A`/`S`/`D`, cursor keys, `Space`) without requiring KERNAL IRQs. |

## Hardware Sprites (Standard 63-byte — Drives Fallback & Collisions)

| Function | Behavior on 6502 |
| --- | --- |
| `sprite_copy_63(ptr: u8, data: [u8])` | Copies 63 bytes of standard sprite data to VIC Bank 2 address `$8000 + (ptr << 6)` (safe slots: `0x10..0x3F` at `$8400–$8FFF` and `0x80..0xFF` at `$A000–$BFFF`). |
| `sprite_set_ptr(slot: u8, ptr: u8)` | Sets sprite pointer `$83F8 + slot`. |
| `sprite_set_pos(slot: u8, x: u16, y: u8)` | Sets sprite X (with `$D010` MSB) and Y registers. |
| `sprite_set_color(slot: u8, color: u8)` | Sets fallback sprite color `$D027 + slot`. |
| `sprite_set_multicolor(mask: u8, mc0: u8, mc1: u8)` | Sets `$D01C` multicolor sprite mask and `$D025`/`$D026` shared colors for 3-color Standard C64 fallback sprites. |
| `sprite_enable(mask: u8)` | Writes `$D015` sprite enable bitmask. |
| `sprite_expand(x_mask: u8, y_mask: u8)` | Writes `$D01D` (X-expand) and `$D017` (Y-expand). |
| `sprite_collisions() -> u8` | Reads (and clears) hardware sprite-sprite collision latch `$D01E`. |

## SID Sound Effects

| Function | Behavior on 6502 |
| --- | --- |
| `sfx_beep(freq_hi: u8, wave: u8)` | Triggers a Voice 1 note (`$D400–$D406`, 50% pulse width set on `$D403=$08`) with fast attack and medium decay (e.g. `wave = 0x20` sawtooth, `0x10` triangle, `0x40` pulse). |
| `sfx_laser()` | Plays a crisp sci-fi laser pulse on SID Voice 2 (`$D407–$D40D`). |
| `sfx_hit()` | Plays a punchy mid-high noise burst on SID Voice 1 (`$D400–$D406`) for enemy kills. |
| `sfx_explode()` | Plays a booming low-frequency noise explosion on SID Voice 3 (`$D40E–$D414`). |

## Standard Ultimate & Ultimate X Enhancements (`UCI $04` & `UCI Target $58`)

`uci_set_std_color` safely no-ops on Stock C64 without UCI; always guard `xmode_*` calls after `xmode_probe()` returns `true` so the exact same `.prg` runs cleanly across Stock C64, Standard Ultimate, and Ultimate X:

```blood
let xmode: bool = std64.xmode_probe()
if xmode {
    std64.xmode_enable(true)
    // upload extended colors, sprite palettes, 126-byte sprites, 4-color tiles...
}
```

| Function | Behavior |
| --- | --- |
| `uci_set_std_color(idx: u8, r: u8, g: u8, b: u8)` | Programs standard palette entry `0..15` via UCI Control Target `$04` (`$53`); no-op on stock C64. |
| `xmode_probe() -> bool` | Checks `$DF1D == $C9` and sends UCI Target `$58` `X_CMD_IDENTIFY`; returns `true` only when Ultimate X is enabled. |
| `xmode_enable(on: bool)` | Enables (`1`) or disables (`0`) X-mode presentation layer (`$58/$02`). |
| `xmode_set_ext_color(idx: u8, r: u8, g: u8, b: u8)` | Sets RGB for extended palette index `idx` (`16..31`) with automatic nearest-color `0..15` fallback (`$58/$10`). |
| `xmode_set_sprite_palette(pal: u8, c1..c7: u8)` | Sets 7 color indices (`0..31`) for sprite palette `pal` (`0..3`) (`$58/$20`). |
| `xmode_bind_sprite(bank: u8, ptr: u8, mode: u8, pal: u8, data: [u8])` | Binds 126 bytes of enhanced sprite art (`SPR_MODE_HIRES_3COLOR` or `SPR_MODE_MULTICOLOR_7COLOR`) to `(bank, ptr)` (`$58/$30`). |
| `xmode_set_tile_palette(pal: u8, c0..c3: u8)` | Sets 4 color indices (`0..31`, or `TILE_COLOR_BG` for live `$D021`) for tile palette `pal` (`0..7`) (`$58/$40`). |
| `xmode_set_tile(tile_id: u16, data: [u8])` | Uploads 16 bytes (`8×8` 2 bpp) to tile index `0..1023` (`$58/$41`). |
| `xmode_set_tile_cell(col: u8, row: u8, attr: u16)` | Sets 16-bit attribute at `(col, row)`: bits `0..9` tile ID, `10..12` palette, `13` H-flip, `14` V-flip, `15` enable (`$58/$50`). |
