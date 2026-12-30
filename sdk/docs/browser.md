# Browser Deployment (`u64x.wasm`)

`browser/` provides a minimal, MIT-licensed, zero-dependency HTML5 Canvas + WebAudio + keyboard player that runs any SDK-compiled `.prg` inside the WebAssembly build of `u64x` (`u64x.wasm`).

## Clean-Room Boot (Zero Copyrighted ROMs)

Standalone SDK `.prg` executables do **not** require copyrighted Commodore BASIC, KERNAL, or CHARGEN ROM images in browser packages:
- `u64x.wasm` parses the `.prg`'s load address and `10 SYS <addr>` stub automatically.
- It installs a minimal 22-byte clean-room KERNAL boot stub (`SEI; CLD; LDX #$FF; TXS; LDA #$36; STA $01; LDA #$2F; STA $00; JSR entry`) and a clean-room 4 KB 8×8 bitmap font covering uppercase `A–Z`, `0–9`, punctuation, space, and inverted reverse-video glyphs (`$80–$FF`, including `$A0` solid block).
- The entire cycle-accurate C64 + Ultimate + Ultimate X emulator compiles to ~217 KB (`u64x.wasm`) and runs at ~2.8 ms/frame (~350 max fps, 7× 50 Hz PAL real time) in modern browsers.

## Offline itch.io Bundle Layout

A self-contained offline browser bundle (ready to zip and upload to itch.io) contains only four static files with no external CDN or server dependencies:

```text
dist/browser/
├── index.html      # Copied from sdk/browser/index.html
├── u64x_web.js     # Copied from sdk/browser/u64x_web.js
├── u64x.wasm       # Built from u64x (`wasm32-unknown-unknown --emit cdylib`)
└── game.prg        # Compiled 6502 executable
```

Query parameters supported by `index.html`:
- `?prg=<filename>` — `.prg` file to fetch (default: `game.prg`)
- `?mode=<0|1|2>` — Initial hardware profile (`0` = Stock C64, `1` = Standard Ultimate, `2` = Ultimate X; default: `2`)

## `U64xWebPlayer` JS API (`browser/u64x_web.js`)

```js
import { U64xWebPlayer } from "./u64x_web.js";

const player = await U64xWebPlayer.load("./u64x.wasm", canvas, 2); // 0=C64, 1=Ultimate, 2=Ultimate X
player.loadPrg(prgBytes);
player.attachKeyboard(window); // Arrow keys, WASD, Space -> Port 2 joystick + CIA1 keyboard matrix
player.start();                // 50 Hz PAL requestAnimationFrame loop
```

Useful methods:
- `player.setHardwareMode(mode, prgBytes)` — Reboot into Stock C64 (`0`), Ultimate (`1`), or Ultimate X (`2`) live.
- `player.enableAudio()` — Unlock 44.1 kHz WebAudio playback on first user gesture.
- `player.stepFrame(playAudio)` — Step one deterministic PAL frame (useful for automated headless browser tests).
- `player.peekRam(addr)` — Read a byte from C64 RAM (`0x0000–0xFFFF`).
- `player.avgFrameMs()` — Running average WASM frame execution time in milliseconds.
