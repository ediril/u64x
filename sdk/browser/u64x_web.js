// u64x SDK — Minimal WebAssembly browser host for `u64x.wasm` (MIT License).
// Emulates C64 (0), Standard Ultimate (1), or Ultimate X (2) at 50 Hz PAL
// with HTML5 Canvas, WebAudio (ScriptProcessor/AudioWorklet-free ring buffer),
// keyboard (WASD + Arrows + Space), and clean-room boot (zero Commodore ROMs).

export class U64xWebPlayer {
  constructor(exports, canvas, hwMode = 2) {
    this.e = exports;
    this.canvas = canvas;
    this.ctx = canvas.getContext("2d");
    this.hwMode = hwMode;
    this.handle = 0n;
    this.rgbaPtr = 0;
    this.rgbaLen = 384 * 272 * 4;
    this.pcmPtr = 0;
    this.pcmCap = 4096; // i16 elements
    this.joyMask = 0;
    this.running = false;
    this.rafId = 0;
    this.lastTime = 0;
    this.accumMs = 0;
    this.frameCount = 0;
    this.totalStepMs = 0;

    // Optional WebAudio playback (started on first user gesture)
    this.audioCtx = null;
    this.audioNextTime = 0;

    this.rgbaPtr = this.e.blood_alloc(this.rgbaLen, 16) >>> 0;
    this.pcmPtr = this.e.blood_alloc(this.pcmCap * 2, 16) >>> 0;
    this.handle = this.e.u64x_wasm_create(hwMode);
  }

  static async load(wasmUrl, canvas, hwMode = 2) {
    const resp = await fetch(wasmUrl);
    const bytes = await resp.arrayBuffer();
    const { instance } = await WebAssembly.instantiate(bytes, {});
    const e = instance.exports;
    if (typeof e.__wasm_call_ctors === "function") {
      e.__wasm_call_ctors();
    }
    return new U64xWebPlayer(e, canvas, hwMode);
  }

  setHardwareMode(hwMode, prgBytes) {
    this.hwMode = hwMode;
    if (this.handle !== 0n) {
      this.e.u64x_wasm_destroy(this.handle);
    }
    this.handle = this.e.u64x_wasm_create(hwMode);
    this.frameCount = 0;
    this.totalStepMs = 0;
    if (prgBytes) {
      return this.loadPrg(prgBytes);
    }
    return true;
  }

  loadPrg(prgBytes) {
    const u8 = prgBytes instanceof Uint8Array ? prgBytes : new Uint8Array(prgBytes);
    const ptr = this.e.blood_alloc(u8.length, 16) >>> 0;
    new Uint8Array(this.e.memory.buffer, ptr, u8.length).set(u8);
    const ok = this.e.u64x_wasm_load_prg(this.handle, ptr, u8.length) >>> 0;
    this.e.blood_free(ptr, u8.length);
    return ok === 1;
  }

  stepFrame(playAudio = true) {
    const t0 = performance.now();
    const samples = this.e.u64x_wasm_step_frame(
      this.handle,
      this.rgbaPtr,
      this.rgbaLen,
      this.pcmPtr,
      this.pcmCap
    ) >>> 0;
    this.totalStepMs += performance.now() - t0;
    this.frameCount += 1;

    // Refresh view in case linear memory grew during step
    const pixels = new Uint8ClampedArray(this.e.memory.buffer, this.rgbaPtr, this.rgbaLen);
    const img = new ImageData(pixels, 384, 272);
    this.ctx.putImageData(img, 0, 0);

    if (playAudio && this.audioCtx && this.audioCtx.state === "running" && samples > 0) {
      this._queuePcm(samples);
    }
    return samples;
  }

  _queuePcm(samples) {
    const stereo = this.hwMode >= 1;
    const channels = stereo ? 2 : 1;
    const frames = Math.floor(samples / channels);
    if (frames <= 0) return;
    const pcm = new Int16Array(this.e.memory.buffer, this.pcmPtr, samples);
    const buf = this.audioCtx.createBuffer(channels, frames, 44100);
    if (stereo) {
      const L = buf.getChannelData(0);
      const R = buf.getChannelData(1);
      for (let i = 0; i < frames; i++) {
        L[i] = pcm[i * 2] / 32768.0;
        R[i] = pcm[i * 2 + 1] / 32768.0;
      }
    } else {
      const M = buf.getChannelData(0);
      for (let i = 0; i < frames; i++) {
        M[i] = pcm[i] / 32768.0;
      }
    }
    const src = this.audioCtx.createBufferSource();
    src.buffer = buf;
    src.connect(this.audioCtx.destination);
    const now = this.audioCtx.currentTime;
    if (this.audioNextTime < now || this.audioNextTime > now + 0.15) {
      this.audioNextTime = now + 0.02;
    }
    src.start(this.audioNextTime);
    this.audioNextTime += frames / 44100;
  }

  enableAudio() {
    if (!this.audioCtx && typeof AudioContext !== "undefined") {
      this.audioCtx = new AudioContext({ sampleRate: 44100 });
    }
    if (this.audioCtx && this.audioCtx.state === "suspended") {
      this.audioCtx.resume();
    }
  }

  setKey(col, row, pressed) {
    this.e.u64x_wasm_set_key(this.handle, col, row, pressed ? 1 : 0);
  }

  setJoy2(mask) {
    this.joyMask = mask & 0x1F;
    this.e.u64x_wasm_set_joy(this.handle, 2, this.joyMask);
  }

  peekRam(addr) {
    return this.e.u64x_wasm_peek_ram(this.handle, addr & 0xFFFF) >>> 0;
  }

  avgFrameMs() {
    return this.frameCount > 0 ? this.totalStepMs / this.frameCount : 0;
  }

  start() {
    if (this.running) return;
    this.running = true;
    this.lastTime = performance.now();
    this.accumMs = 0;
    const tick = (now) => {
      if (!this.running) return;
      const dt = Math.min(now - this.lastTime, 100);
      this.lastTime = now;
      this.accumMs += dt;
      let stepped = 0;
      while (this.accumMs >= 20 && stepped < 3) {
        this.stepFrame(true);
        this.accumMs -= 20;
        stepped++;
      }
      this.rafId = requestAnimationFrame(tick);
    };
    this.rafId = requestAnimationFrame(tick);
  }

  stop() {
    this.running = false;
    if (this.rafId) cancelAnimationFrame(this.rafId);
  }

  attachKeyboard(target = window) {
    const joyBitFor = (code) => {
      if (code === "ArrowUp" || code === "KeyW") return 0x01;
      if (code === "ArrowDown" || code === "KeyS") return 0x02;
      if (code === "ArrowLeft" || code === "KeyA") return 0x04;
      if (code === "ArrowRight" || code === "KeyD") return 0x08;
      if (code === "Space" || code === "ShiftRight" || code === "AltLeft") return 0x10;
      return 0;
    };
    const keyMatrixFor = (code) => {
      if (code === "KeyW") return [1, 1];
      if (code === "KeyA") return [1, 2];
      if (code === "KeyS") return [1, 5];
      if (code === "KeyD") return [2, 2];
      if (code === "Space") return [7, 4];
      return null;
    };
    target.addEventListener("keydown", (ev) => {
      this.enableAudio();
      const jb = joyBitFor(ev.code);
      if (jb) {
        ev.preventDefault();
        this.setJoy2(this.joyMask | jb);
      }
      const km = keyMatrixFor(ev.code);
      if (km) this.setKey(km[0], km[1], true);
    });
    target.addEventListener("keyup", (ev) => {
      const jb = joyBitFor(ev.code);
      if (jb) {
        ev.preventDefault();
        this.setJoy2(this.joyMask & ~jb);
      }
      const km = keyMatrixFor(ev.code);
      if (km) this.setKey(km[0], km[1], false);
    });
  }
}
