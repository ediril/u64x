// Minimal C11 SDL2 window, input, and push-model audio host shim for u64x.
// Keeps SDL_Event / SDL_AudioSpec struct layouts out of Blood FFI declarations.

#include <SDL2/SDL.h>
#include <stdint.h>
#include <stddef.h>

static SDL_Window *g_window = NULL;
static SDL_Renderer *g_renderer = NULL;
static SDL_Texture *g_texture = NULL;
static SDL_AudioDeviceID g_audio_dev = 0;
static int32_t g_sample_rate = 44100;

int32_t u64x_sdl_init(const char *title, int32_t width, int32_t height, int32_t scale, int32_t sample_rate) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS) != 0) {
        return -1;
    }

    int32_t win_w = width * (scale > 0 ? scale : 2);
    int32_t win_h = height * (scale > 0 ? scale : 2);

    g_window = SDL_CreateWindow(
        title ? title : "u64x",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        win_w,
        win_h,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
    );
    if (!g_window) {
        SDL_Quit();
        return -2;
    }

    g_renderer = SDL_CreateRenderer(
        g_window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (!g_renderer) {
        g_renderer = SDL_CreateRenderer(g_window, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!g_renderer) {
        SDL_DestroyWindow(g_window);
        g_window = NULL;
        SDL_Quit();
        return -3;
    }

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0"); // crisp nearest-neighbor pixels
    SDL_RenderSetLogicalSize(g_renderer, width, height);

    g_texture = SDL_CreateTexture(
        g_renderer,
        SDL_PIXELFORMAT_ABGR8888, // R,G,B,A in memory on little-endian
        SDL_TEXTUREACCESS_STREAMING,
        width,
        height
    );
    if (!g_texture) {
        SDL_DestroyRenderer(g_renderer);
        SDL_DestroyWindow(g_window);
        g_renderer = NULL;
        g_window = NULL;
        SDL_Quit();
        return -4;
    }

    g_sample_rate = sample_rate > 0 ? sample_rate : 44100;
    SDL_AudioSpec want;
    SDL_zero(want);
    want.freq = g_sample_rate;
    want.format = AUDIO_S16LSB;
    want.channels = 1;
    want.samples = 1024;
    want.callback = NULL; // push model via SDL_QueueAudio

    g_audio_dev = SDL_OpenAudioDevice(NULL, 0, &want, NULL, 0);
    if (g_audio_dev != 0) {
        SDL_PauseAudioDevice(g_audio_dev, 0);
    }

    return 0;
}

void u64x_sdl_present(const uint8_t *rgba, int32_t pitch) {
    if (!g_renderer || !g_texture || !rgba) {
        return;
    }
    SDL_UpdateTexture(g_texture, NULL, rgba, pitch);
    SDL_SetRenderDrawColor(g_renderer, 0, 0, 0, 255);
    SDL_RenderClear(g_renderer);
    SDL_RenderCopy(g_renderer, g_texture, NULL, NULL);
    SDL_RenderPresent(g_renderer);
}

void u64x_sdl_queue_audio(const int16_t *samples, int32_t count) {
    if (g_audio_dev == 0 || !samples || count <= 0) {
        return;
    }
    // Bound queued latency to ~120 ms so window drags never build up audio lag
    uint32_t max_bytes = (uint32_t)(g_sample_rate * 2 / 8);
    if (SDL_GetQueuedAudioSize(g_audio_dev) > max_bytes) {
        SDL_ClearQueuedAudio(g_audio_dev);
    }
    SDL_QueueAudio(g_audio_dev, samples, (uint32_t)count * (uint32_t)sizeof(int16_t));
}

uint32_t u64x_sdl_queued_audio_bytes(void) {
    if (g_audio_dev == 0) {
        return 0;
    }
    return SDL_GetQueuedAudioSize(g_audio_dev);
}

// Compact event packing:
//   0                 -> queue empty
//   1                 -> QUIT (window close or Cmd+Q)
//   4                 -> CYCLE_JOY (Cmd+J)
//   5                 -> RESET (Cmd+R)
//   6                 -> TOGGLE_WARP (Cmd+T)
//   7                 -> RESTORE_DOWN (Cmd+Backspace)
//   8                 -> FOCUS_LOST (release all held keys & joystick)
//   (2 << 16) | scan  -> KEYDOWN (non-repeat)
//   (3 << 16) | scan  -> KEYUP
int32_t u64x_sdl_poll_event(void) {
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            return 1;
        }
        if (ev.type == SDL_WINDOWEVENT && ev.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            return 8;
        }
        if (ev.type == SDL_KEYDOWN) {
            if (ev.key.repeat) {
                continue;
            }
            if (ev.key.keysym.mod & KMOD_GUI) {
                switch (ev.key.keysym.scancode) {
                    case SDL_SCANCODE_Q: return 1;
                    case SDL_SCANCODE_J: return 4;
                    case SDL_SCANCODE_R: return 5;
                    case SDL_SCANCODE_T: return 6;
                    case SDL_SCANCODE_BACKSPACE: return 7;
                    default: continue; // Swallow other Cmd+ shortcuts (e.g. Cmd+H/M/Tab)
                }
            }
            return (2 << 16) | ((int32_t)ev.key.keysym.scancode & 0xFFFF);
        }
        if (ev.type == SDL_KEYUP) {
            return (3 << 16) | ((int32_t)ev.key.keysym.scancode & 0xFFFF);
        }
    }
    return 0;
}

void u64x_sdl_delay(uint32_t ms) {
    SDL_Delay(ms);
}

void u64x_sdl_set_title(const char *title) {
    if (g_window && title) {
        SDL_SetWindowTitle(g_window, title);
    }
}

void u64x_sdl_shutdown(void) {
    if (g_audio_dev != 0) {
        SDL_CloseAudioDevice(g_audio_dev);
        g_audio_dev = 0;
    }
    if (g_texture) {
        SDL_DestroyTexture(g_texture);
        g_texture = NULL;
    }
    if (g_renderer) {
        SDL_DestroyRenderer(g_renderer);
        g_renderer = NULL;
    }
    if (g_window) {
        SDL_DestroyWindow(g_window);
        g_window = NULL;
    }
    SDL_Quit();
}
