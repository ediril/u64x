// Minimal C11 SDL2 window, input, and push-model audio host shim for u64x.
// Keeps SDL_Event / SDL_AudioSpec struct layouts out of Blood FFI declarations.

#include <SDL2/SDL.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <math.h>

#if defined(__APPLE__)
#include <objc/runtime.h>
#include <objc/message.h>
static id g_nap_activity = nil;
static id g_nswindow = nil;
static id g_menu_target = nil;
static id g_mi_joy2 = nil;
static id g_mi_joy1 = nil;
static id g_mi_joy_off = nil;
static id g_mi_warp = nil;
static id g_mi_auto_warp = nil;
static id g_mi_mute = nil;
static id g_mi_help = nil;
static id g_mi_mouse = nil;
static uint8_t g_icon_rgba[256 * 256 * 4];

typedef struct {
    double width;
    double height;
} U64xSize;

// Ring buffer for events dispatched from native macOS NSMenu callbacks
#define MENU_EV_CAP 16
static int32_t g_menu_q[MENU_EV_CAP];
static int32_t g_menu_head = 0;
static int32_t g_menu_tail = 0;

static void u64x_push_menu_event(int32_t ev) {
    int32_t next = (g_menu_tail + 1) % MENU_EV_CAP;
    if (next != g_menu_head) {
        g_menu_q[g_menu_tail] = ev;
        g_menu_tail = next;
    }
}

static int32_t u64x_pop_menu_event(void) {
    if (g_menu_head == g_menu_tail) {
        return 0;
    }
    int32_t ev = g_menu_q[g_menu_head];
    g_menu_head = (g_menu_head + 1) % MENU_EV_CAP;
    return ev;
}

static id u64x_nsstr(const char *s) {
    Class cls = objc_getClass("NSString");
    return ((id (*)(Class, SEL, const char *))objc_msgSend)(
        cls, sel_registerName("stringWithUTF8String:"), s
    );
}

static void u64x_menu_action_imp(id self, SEL _cmd, id sender) {
    (void)self;
    (void)_cmd;
    if (!sender) {
        return;
    }
    long tag = ((long (*)(id, SEL))objc_msgSend)(sender, sel_registerName("tag"));
    if (tag > 0) {
        u64x_push_menu_event((int32_t)tag);
    }
}

static id u64x_make_menu_item(
    const char *title,
    id target,
    SEL action,
    const char *key,
    uint64_t mod,
    long tag
) {
    Class cls = objc_getClass("NSMenuItem");
    id alloc = ((id (*)(Class, SEL))objc_msgSend)(cls, sel_registerName("alloc"));
    id item = ((id (*)(id, SEL, id, SEL, id))objc_msgSend)(
        alloc,
        sel_registerName("initWithTitle:action:keyEquivalent:"),
        u64x_nsstr(title),
        action,
        u64x_nsstr(key)
    );
    if (target != nil) {
        ((void (*)(id, SEL, id))objc_msgSend)(item, sel_registerName("setTarget:"), target);
    }
    if (mod != 0ULL) {
        ((void (*)(id, SEL, uint64_t))objc_msgSend)(
            item, sel_registerName("setKeyEquivalentModifierMask:"), mod
        );
    }
    ((void (*)(id, SEL, long))objc_msgSend)(item, sel_registerName("setTag:"), tag);
    return item;
}

static id u64x_make_submenu(const char *title) {
    Class cls = objc_getClass("NSMenu");
    id alloc = ((id (*)(Class, SEL))objc_msgSend)(cls, sel_registerName("alloc"));
    id menu = ((id (*)(id, SEL, id))objc_msgSend)(
        alloc, sel_registerName("initWithTitle:"), u64x_nsstr(title)
    );
    ((void (*)(id, SEL, signed char))objc_msgSend)(menu, sel_registerName("setAutoenablesItems:"), 0);
    return menu;
}

static void u64x_menu_add(id menu, id item) {
    ((void (*)(id, SEL, id))objc_msgSend)(menu, sel_registerName("addItem:"), item);
}

static void u64x_menu_add_sep(id menu) {
    Class cls = objc_getClass("NSMenuItem");
    id sep = ((id (*)(Class, SEL))objc_msgSend)(cls, sel_registerName("separatorItem"));
    u64x_menu_add(menu, sep);
}

static void u64x_setup_macos_menu(void) {
    Class app_cls = objc_getClass("NSApplication");
    if (!app_cls) {
        return;
    }
    id app = ((id (*)(Class, SEL))objc_msgSend)(app_cls, sel_registerName("sharedApplication"));
    if (!app) {
        return;
    }

    SEL act = sel_registerName("onU64xMenu:");
    if (g_menu_target == nil) {
        Class target_cls = objc_getClass("U64xMenuTarget");
        if (!target_cls) {
            Class super_cls = objc_getClass("NSObject");
            target_cls = objc_allocateClassPair(super_cls, "U64xMenuTarget", 0);
            if (!target_cls) {
                return;
            }
            class_addMethod(target_cls, act, (IMP)u64x_menu_action_imp, "v@:@");
            objc_registerClassPair(target_cls);
        }
        g_menu_target = ((id (*)(Class, SEL))objc_msgSend)(target_cls, sel_registerName("new"));
    }

    const uint64_t CMD = 1ULL << 20;
    const uint64_t SHIFT = 1ULL << 17;

    id menubar = u64x_make_submenu("");

    // App menu ("u64x")
    id app_item = u64x_make_menu_item("u64x", nil, NULL, "", 0ULL, 0);
    id app_menu = u64x_make_submenu("u64x");
    u64x_menu_add(app_menu, u64x_make_menu_item("Quit u64x", g_menu_target, act, "q", CMD, 1));
    ((void (*)(id, SEL, id))objc_msgSend)(app_item, sel_registerName("setSubmenu:"), app_menu);
    u64x_menu_add(menubar, app_item);

    // Machine menu
    id mach_item = u64x_make_menu_item("Machine", nil, NULL, "", 0ULL, 0);
    id mach_menu = u64x_make_submenu("Machine");
    g_mi_warp = u64x_make_menu_item("Warp Speed", g_menu_target, act, "w", CMD, 6);
    g_mi_auto_warp = u64x_make_menu_item("Auto-Warp on Disk Load", g_menu_target, act, "", 0ULL, 14);
    u64x_menu_add(mach_menu, g_mi_warp);
    u64x_menu_add(mach_menu, g_mi_auto_warp);
    u64x_menu_add_sep(mach_menu);
    g_mi_mute = u64x_make_menu_item("Mute Audio", g_menu_target, act, "m", CMD | SHIFT, 15);
    u64x_menu_add(mach_menu, g_mi_mute);
    u64x_menu_add(mach_menu, u64x_make_menu_item("Volume Up", g_menu_target, act, "=", CMD, 16));
    u64x_menu_add(mach_menu, u64x_make_menu_item("Volume Down", g_menu_target, act, "-", CMD, 17));
    u64x_menu_add_sep(mach_menu);
    u64x_menu_add(mach_menu, u64x_make_menu_item("Restore (NMI)", g_menu_target, act, "\x08", CMD, 7));
    u64x_menu_add(mach_menu, u64x_make_menu_item("Hardware Reset", g_menu_target, act, "r", CMD, 5));
    ((void (*)(id, SEL, id))objc_msgSend)(mach_item, sel_registerName("setSubmenu:"), mach_menu);
    u64x_menu_add(menubar, mach_item);

    // Input menu
    id inp_item = u64x_make_menu_item("Input", nil, NULL, "", 0ULL, 0);
    id inp_menu = u64x_make_submenu("Input");
    g_mi_joy2 = u64x_make_menu_item("Joystick: Port 2 (Arrows + Opt/Ctrl/RShift)", g_menu_target, act, "2", CMD, 10);
    g_mi_joy1 = u64x_make_menu_item("Joystick: Port 1 (Arrows + Opt/Ctrl/RShift)", g_menu_target, act, "1", CMD, 11);
    g_mi_joy_off = u64x_make_menu_item("Keyboard Only (Arrows = Crsr)", g_menu_target, act, "0", CMD, 12);
    u64x_menu_add(inp_menu, g_mi_joy2);
    u64x_menu_add(inp_menu, g_mi_joy1);
    u64x_menu_add(inp_menu, g_mi_joy_off);
    u64x_menu_add_sep(inp_menu);
    u64x_menu_add(inp_menu, u64x_make_menu_item("Toggle Joystick On/Off", g_menu_target, act, "j", CMD, 4));
    u64x_menu_add(inp_menu, u64x_make_menu_item("Swap Port 2 / Port 1", g_menu_target, act, "j", CMD | SHIFT, 9));
    u64x_menu_add_sep(inp_menu);
    g_mi_mouse = u64x_make_menu_item("1351 Mouse Capture (Port 1)", g_menu_target, act, "g", CMD, 18);
    u64x_menu_add(inp_menu, g_mi_mouse);
    ((void (*)(id, SEL, id))objc_msgSend)(inp_item, sel_registerName("setSubmenu:"), inp_menu);
    u64x_menu_add(menubar, inp_item);

    // Help menu
    id help_item = u64x_make_menu_item("Help", nil, NULL, "", 0ULL, 0);
    id help_menu = u64x_make_submenu("Help");
    g_mi_help = u64x_make_menu_item("Controls Overlay", g_menu_target, act, "/", CMD, 13);
    u64x_menu_add(help_menu, g_mi_help);
    ((void (*)(id, SEL, id))objc_msgSend)(help_item, sel_registerName("setSubmenu:"), help_menu);
    u64x_menu_add(menubar, help_item);

    ((void (*)(id, SEL, id))objc_msgSend)(app, sel_registerName("setMainMenu:"), menubar);
}

static void u64x_draw_icon_glyph(
    uint8_t *rgba,
    int size,
    const uint8_t g[7],
    int ox,
    int oy,
    int cell,
    uint8_t r,
    uint8_t gr,
    uint8_t b,
    uint8_t a
) {
    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 5; col++) {
            if ((g[row] & (0x10 >> col)) == 0) {
                continue;
            }
            for (int dy = 0; dy < cell; dy++) {
                for (int dx = 0; dx < cell; dx++) {
                    int x = ox + col * cell + dx;
                    int y = oy + row * cell + dy;
                    if (x >= 0 && x < size && y >= 0 && y < size) {
                        int off = (y * size + x) * 4;
                        if (a == 255) {
                            rgba[off] = r;
                            rgba[off + 1] = gr;
                            rgba[off + 2] = b;
                            rgba[off + 3] = 255;
                        } else {
                            int inv = 255 - a;
                            rgba[off] = (uint8_t)((r * a + rgba[off] * inv) / 255);
                            rgba[off + 1] = (uint8_t)((gr * a + rgba[off + 1] * inv) / 255);
                            rgba[off + 2] = (uint8_t)((b * a + rgba[off + 2] * inv) / 255);
                        }
                    }
                }
            }
        }
    }
}

static float u64x_sd_round_box(float px, float py, float cx, float cy, float hx, float hy, float rad) {
    float qx = fabsf(px - cx) - (hx - rad);
    float qy = fabsf(py - cy) - (hy - rad);
    float ox = qx > 0.0f ? qx : 0.0f;
    float oy = qy > 0.0f ? qy : 0.0f;
    float inside = qx > qy ? qx : qy;
    if (inside > 0.0f) {
        inside = 0.0f;
    }
    return sqrtf(ox * ox + oy * oy) + inside - rad;
}

static void u64x_setup_macos_icon(void) {
    const int size = 256;
    memset(g_icon_rgba, 0, sizeof(g_icon_rgba));
    const float cx = size * 0.5f;
    const float cy = size * 0.5f;
    const float half = size * 0.415f; // macOS HIG squircle inset
    const float rad = size * 0.095f;

    static const uint8_t stripes[5][3] = {
        {224,  74,  63}, // red
        {232, 138,  46}, // orange
        {236, 212,  77}, // yellow
        { 88, 184,  78}, // green
        { 86, 180, 233}, // cyan
    };
    static const uint8_t glyph_u[7] = {0x00, 0x00, 0x11, 0x11, 0x11, 0x11, 0x0E};
    static const uint8_t glyph_6[7] = {0x0E, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x0E};
    static const uint8_t glyph_4[7] = {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02};
    static const uint8_t glyph_x[7] = {0x00, 0x00, 0x11, 0x0A, 0x04, 0x0A, 0x11};

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            float d = u64x_sd_round_box((float)x + 0.5f, (float)y + 0.5f, cx, cy, half, half, rad);
            if (d > 1.0f) {
                continue;
            }
            float cov = d < -1.0f ? 1.0f : (1.0f - d) * 0.5f;
            float t = ((float)y - (cy - half)) / (2.0f * half);
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;

            uint8_t r = (uint8_t)(58.0f - 18.0f * t);
            uint8_t g = (uint8_t)(46.0f - 16.0f * t);
            uint8_t b = (uint8_t)(132.0f - 32.0f * t);

            if (d > -7.0f) {
                r = 124; g = 112; b = 218;
            } else if (y >= 172 && y < 207) {
                int idx = (y - 172) / 7;
                if (idx >= 0 && idx < 5) {
                    r = stripes[idx][0];
                    g = stripes[idx][1];
                    b = stripes[idx][2];
                }
            }

            int off = (y * size + x) * 4;
            g_icon_rgba[off] = r;
            g_icon_rgba[off + 1] = g;
            g_icon_rgba[off + 2] = b;
            g_icon_rgba[off + 3] = (uint8_t)(cov * 255.0f + 0.5f);
        }
    }

    const int cell = 8;
    const int ox = 39;
    const int oy = 76;
    u64x_draw_icon_glyph(g_icon_rgba, size, glyph_u, ox + 3,       oy + 3, cell, 18, 12, 52, 160);
    u64x_draw_icon_glyph(g_icon_rgba, size, glyph_6, ox + 46 + 3,  oy + 3, cell, 18, 12, 52, 160);
    u64x_draw_icon_glyph(g_icon_rgba, size, glyph_4, ox + 92 + 3,  oy + 3, cell, 18, 12, 52, 160);
    u64x_draw_icon_glyph(g_icon_rgba, size, glyph_x, ox + 138 + 3, oy + 3, cell, 18, 12, 52, 160);
    u64x_draw_icon_glyph(g_icon_rgba, size, glyph_u, ox,           oy,     cell, 168, 224, 248, 255);
    u64x_draw_icon_glyph(g_icon_rgba, size, glyph_6, ox + 46,      oy,     cell, 246, 248, 255, 255);
    u64x_draw_icon_glyph(g_icon_rgba, size, glyph_4, ox + 92,      oy,     cell, 246, 248, 255, 255);
    u64x_draw_icon_glyph(g_icon_rgba, size, glyph_x, ox + 138,     oy,     cell, 168, 224, 248, 255);

    Class rep_cls = objc_getClass("NSBitmapImageRep");
    Class img_cls = objc_getClass("NSImage");
    Class app_cls = objc_getClass("NSApplication");
    if (!rep_cls || !img_cls || !app_cls) {
        return;
    }
    unsigned char *planes[5] = { g_icon_rgba, NULL, NULL, NULL, NULL };
    id rep_alloc = ((id (*)(Class, SEL))objc_msgSend)(rep_cls, sel_registerName("alloc"));
    id rep = ((id (*)(id, SEL, unsigned char **, long, long, long, long, signed char, signed char, id, long, long))objc_msgSend)(
        rep_alloc,
        sel_registerName("initWithBitmapDataPlanes:pixelsWide:pixelsHigh:bitsPerSample:samplesPerPixel:hasAlpha:isPlanar:colorSpaceName:bytesPerRow:bitsPerPixel:"),
        planes, (long)size, (long)size, 8L, 4L, (signed char)1, (signed char)0,
        u64x_nsstr("NSDeviceRGBColorSpace"), (long)(size * 4), 32L
    );
    if (!rep) {
        return;
    }
    id img_alloc = ((id (*)(Class, SEL))objc_msgSend)(img_cls, sel_registerName("alloc"));
    U64xSize sz = { (double)size, (double)size };
    id img = ((id (*)(id, SEL, U64xSize))objc_msgSend)(img_alloc, sel_registerName("initWithSize:"), sz);
    if (!img) {
        return;
    }
    ((void (*)(id, SEL, id))objc_msgSend)(img, sel_registerName("addRepresentation:"), rep);
    id app = ((id (*)(Class, SEL))objc_msgSend)(app_cls, sel_registerName("sharedApplication"));
    if (app) {
        ((void (*)(id, SEL, id))objc_msgSend)(app, sel_registerName("setApplicationIconImage:"), img);
    }
}

static void u64x_capture_nswindow_and_metal(SDL_Renderer *renderer) {
    Class app_cls = objc_getClass("NSApplication");
    if (app_cls) {
        id app = ((id (*)(Class, SEL))objc_msgSend)(app_cls, sel_registerName("sharedApplication"));
        if (app) {
            id wins = ((id (*)(id, SEL))objc_msgSend)(app, sel_registerName("windows"));
            if (wins) {
                unsigned long cnt = ((unsigned long (*)(id, SEL))objc_msgSend)(wins, sel_registerName("count"));
                if (cnt > 0UL) {
                    g_nswindow = ((id (*)(id, SEL, unsigned long))objc_msgSend)(
                        wins, sel_registerName("objectAtIndex:"), 0UL
                    );
                }
            }
        }
    }
    if (renderer) {
        void *mlayer = SDL_RenderGetMetalLayer(renderer);
        if (mlayer) {
            SEL set_sync = sel_registerName("setDisplaySyncEnabled:");
            signed char responds = ((signed char (*)(id, SEL, SEL))objc_msgSend)(
                (id)mlayer, sel_registerName("respondsToSelector:"), set_sync
            );
            if (responds) {
                ((void (*)(id, SEL, signed char))objc_msgSend)((id)mlayer, set_sync, (signed char)0);
            }
        }
    }
}

static void u64x_disable_app_nap(void) {
    if (g_nap_activity != nil) {
        return;
    }
    Class pi_cls = objc_getClass("NSProcessInfo");
    if (!pi_cls) {
        return;
    }
    id pi = ((id (*)(Class, SEL))objc_msgSend)(pi_cls, sel_registerName("processInfo"));
    id reason = u64x_nsstr("u64x real-time audio emulation");
    // NSActivityUserInitiatedAllowingIdleSystemSleep (0x00EFFFFFULL) | NSActivityLatencyCritical
    uint64_t opts = 0x00EFFFFFULL | 0xFF00000000ULL;
    g_nap_activity = ((id (*)(id, SEL, uint64_t, id))objc_msgSend)(
        pi, sel_registerName("beginActivityWithOptions:reason:"), opts, reason
    );
    if (g_nap_activity != nil) {
        ((void (*)(id, SEL))objc_msgSend)(g_nap_activity, sel_registerName("retain"));
    }
}

static void u64x_enable_app_nap(void) {
    if (g_nap_activity == nil) {
        return;
    }
    Class pi_cls = objc_getClass("NSProcessInfo");
    if (pi_cls) {
        id pi = ((id (*)(Class, SEL))objc_msgSend)(pi_cls, sel_registerName("processInfo"));
        ((void (*)(id, SEL, id))objc_msgSend)(pi, sel_registerName("endActivity:"), g_nap_activity);
    }
    ((void (*)(id, SEL))objc_msgSend)(g_nap_activity, sel_registerName("release"));
    g_nap_activity = nil;
}
#endif

static SDL_Window *g_window = NULL;
static SDL_Renderer *g_renderer = NULL;
static SDL_Texture *g_texture = NULL;
static SDL_AudioDeviceID g_audio_dev = 0;
static int32_t g_sample_rate = 44100;
static int32_t g_mouse_captured = 0;
static int32_t g_mouse_dx = 0;
static int32_t g_mouse_dy = 0;
static int32_t g_mouse_btns = 0;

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

    // Avoid SDL_RENDERER_PRESENTVSYNC: PAL is 50.125 Hz (not 60/120 Hz), and macOS
    // Metal throttles/stalls VSync presents on background or occluded windows.
    // Emulation pacing is driven by the audio queue (or PAL wall clock if muted/headless).
    g_renderer = SDL_CreateRenderer(
        g_window,
        -1,
        SDL_RENDERER_ACCELERATED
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
    want.channels = 2; // stereo interleaved (SID 1 + Dual SID 2 + Ultimate Audio sampler)
    want.samples = 512;
    want.callback = NULL; // push model via SDL_QueueAudio

    g_audio_dev = SDL_OpenAudioDevice(NULL, 0, &want, NULL, 0);
    if (g_audio_dev != 0) {
        SDL_PauseAudioDevice(g_audio_dev, 0);
    }

#if defined(__APPLE__)
    u64x_disable_app_nap();
    u64x_setup_macos_menu();
    u64x_setup_macos_icon();
    u64x_capture_nswindow_and_metal(g_renderer);
#endif

    return 0;
}

void u64x_sdl_sync_menu(int32_t joy_mode, int32_t warp, int32_t auto_warp, int32_t muted, int32_t show_help, int32_t mouse_cap) {
#if defined(__APPLE__)
    SEL set_state = sel_registerName("setState:");
    if (g_mi_joy2 != nil) {
        ((void (*)(id, SEL, long))objc_msgSend)(g_mi_joy2, set_state, joy_mode == 1 ? 1L : 0L);
    }
    if (g_mi_joy1 != nil) {
        ((void (*)(id, SEL, long))objc_msgSend)(g_mi_joy1, set_state, joy_mode == 2 ? 1L : 0L);
    }
    if (g_mi_joy_off != nil) {
        ((void (*)(id, SEL, long))objc_msgSend)(g_mi_joy_off, set_state, joy_mode == 0 ? 1L : 0L);
    }
    if (g_mi_warp != nil) {
        ((void (*)(id, SEL, long))objc_msgSend)(g_mi_warp, set_state, warp != 0 ? 1L : 0L);
    }
    if (g_mi_auto_warp != nil) {
        ((void (*)(id, SEL, long))objc_msgSend)(g_mi_auto_warp, set_state, auto_warp != 0 ? 1L : 0L);
    }
    if (g_mi_mute != nil) {
        ((void (*)(id, SEL, long))objc_msgSend)(g_mi_mute, set_state, muted != 0 ? 1L : 0L);
    }
    if (g_mi_help != nil) {
        ((void (*)(id, SEL, long))objc_msgSend)(g_mi_help, set_state, show_help != 0 ? 1L : 0L);
    }
    if (g_mi_mouse != nil) {
        ((void (*)(id, SEL, long))objc_msgSend)(g_mi_mouse, set_state, mouse_cap != 0 ? 1L : 0L);
    }
#else
    (void)joy_mode;
    (void)warp;
    (void)auto_warp;
    (void)muted;
    (void)show_help;
    (void)mouse_cap;
#endif
}

void u64x_sdl_set_mouse_capture(int32_t on) {
    g_mouse_captured = on ? 1 : 0;
    g_mouse_dx = 0;
    g_mouse_dy = 0;
    if (!g_mouse_captured) {
        g_mouse_btns = 0;
    }
    SDL_SetRelativeMouseMode(g_mouse_captured ? SDL_TRUE : SDL_FALSE);
}

int32_t u64x_sdl_mouse_dx(void) {
    int32_t d = g_mouse_dx;
    g_mouse_dx = 0;
    return d;
}

int32_t u64x_sdl_mouse_dy(void) {
    int32_t d = g_mouse_dy;
    g_mouse_dy = 0;
    return d;
}

int32_t u64x_sdl_mouse_buttons(void) {
    return g_mouse_btns;
}

void u64x_sdl_present(const uint8_t *rgba, int32_t pitch) {
    if (!g_renderer || !g_texture || !rgba || !g_window) {
        return;
    }
    uint32_t flags = SDL_GetWindowFlags(g_window);
    if (flags & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN)) {
        return;
    }
#if defined(__APPLE__)
    // Skip Metal present when fully occluded (covered by another window or on another Space);
    // otherwise [CAMetalLayer nextDrawable] blocks the main thread for 1 second per timeout!
    if (g_nswindow != nil) {
        unsigned long occ = ((unsigned long (*)(id, SEL))objc_msgSend)(
            g_nswindow, sel_registerName("occlusionState")
        );
        if ((occ & (1UL << 1)) == 0UL) { // !NSWindowOcclusionStateVisible
            return;
        }
    }
#endif
    // When unfocused, prioritize keeping the audio queue healthy over presenting every frame
    if (!(flags & SDL_WINDOW_INPUT_FOCUS) && g_audio_dev != 0) {
        uint32_t low_water = (uint32_t)(g_sample_rate * 4 / 20); // ~50 ms stereo s16le
        if (SDL_GetQueuedAudioSize(g_audio_dev) < low_water) {
            return;
        }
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
    // Bound queued latency to ~250 ms so long OS suspends never accumulate unbounded lag
    uint32_t max_bytes = (uint32_t)(g_sample_rate * 4 / 4); // ~250 ms stereo s16le
    if (SDL_GetQueuedAudioSize(g_audio_dev) > max_bytes) {
        SDL_ClearQueuedAudio(g_audio_dev);
    }
    SDL_QueueAudio(g_audio_dev, samples, (uint32_t)count * (uint32_t)sizeof(int16_t));
}

int32_t u64x_sdl_audio_active(void) {
    return g_audio_dev != 0 ? 1 : 0;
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
//   4                 -> TOGGLE_JOY (Cmd+J)
//   5                 -> RESET (Cmd+R)
//   6                 -> TOGGLE_WARP (Cmd+W)
//   7                 -> RESTORE_PULSE (Cmd+Backspace or menu)
//   8                 -> FOCUS_LOST (release all held keys & joystick)
//   9                 -> SWAP_JOY_PORT (Cmd+Shift+J or Shift+F9)
//   10                -> SET_JOY_PORT2 (Cmd+2 or menu)
//   11                -> SET_JOY_PORT1 (Cmd+1 or menu)
//   12                -> SET_JOY_OFF (Cmd+0 or menu)
//   13                -> TOGGLE_HELP (Cmd+/ or menu)
//   (2 << 16) | scan  -> KEYDOWN (non-repeat)
//   (3 << 16) | scan  -> KEYUP
int32_t u64x_sdl_poll_event(void) {
#if defined(__APPLE__)
    int32_t mev = u64x_pop_menu_event();
    if (mev != 0) {
        return mev;
    }
#endif
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            return 1;
        }
        if (ev.type == SDL_WINDOWEVENT && ev.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            if (g_mouse_captured) {
                u64x_sdl_set_mouse_capture(0);
            }
            return 8;
        }
        if (ev.type == SDL_MOUSEMOTION && g_mouse_captured) {
            g_mouse_dx += ev.motion.xrel;
            g_mouse_dy += ev.motion.yrel;
            continue;
        }
        if (ev.type == SDL_MOUSEBUTTONDOWN && g_mouse_captured) {
            if (ev.button.button == SDL_BUTTON_LEFT)  g_mouse_btns |= 0x01;
            if (ev.button.button == SDL_BUTTON_RIGHT) g_mouse_btns |= 0x02;
            continue;
        }
        if (ev.type == SDL_MOUSEBUTTONUP && g_mouse_captured) {
            if (ev.button.button == SDL_BUTTON_LEFT)  g_mouse_btns &= ~0x01;
            if (ev.button.button == SDL_BUTTON_RIGHT) g_mouse_btns &= ~0x02;
            continue;
        }
        if (ev.type == SDL_KEYDOWN) {
            if (ev.key.repeat) {
                continue;
            }
            if ((ev.key.keysym.mod & KMOD_SHIFT) && !(ev.key.keysym.mod & KMOD_GUI)
                && ev.key.keysym.scancode == SDL_SCANCODE_F9) {
                return 9;
            }
            if (ev.key.keysym.mod & KMOD_GUI) {
#if defined(__APPLE__)
                // Native macOS NSMenu handles Cmd+ shortcuts via performKeyEquivalent:;
                // ignore KMOD_GUI SDL_KEYDOWN here to avoid duplicate triggers or C64 key leaks.
                continue;
#else
                switch (ev.key.keysym.scancode) {
                    case SDL_SCANCODE_Q: return 1;
                    case SDL_SCANCODE_J: return (ev.key.keysym.mod & KMOD_SHIFT) ? 9 : 4;
                    case SDL_SCANCODE_R: return 5;
                    case SDL_SCANCODE_W: return 6;
                    case SDL_SCANCODE_BACKSPACE: return 7;
                    case SDL_SCANCODE_2: return 10;
                    case SDL_SCANCODE_1: return 11;
                    case SDL_SCANCODE_0: return 12;
                    case SDL_SCANCODE_SLASH: return 13;
                    case SDL_SCANCODE_M: return (ev.key.keysym.mod & KMOD_SHIFT) ? 15 : 0;
                    case SDL_SCANCODE_EQUALS: return 16;
                    case SDL_SCANCODE_MINUS: return 17;
                    case SDL_SCANCODE_G: return 18;
                    default: continue;
                }
#endif
            }
            return (2 << 16) | ((int32_t)ev.key.keysym.scancode & 0xFFFF);
        }
        if (ev.type == SDL_KEYUP) {
            return (3 << 16) | ((int32_t)ev.key.keysym.scancode & 0xFFFF);
        }
#if defined(__APPLE__)
        mev = u64x_pop_menu_event();
        if (mev != 0) {
            return mev;
        }
#endif
    }
    return 0;
}

int32_t u64x_sdl_joy_mask(void) {
    if (!g_window || !(SDL_GetWindowFlags(g_window) & SDL_WINDOW_INPUT_FOCUS)) {
        return 0;
    }
    int numkeys = 0;
    const Uint8 *ks = SDL_GetKeyboardState(&numkeys);
    SDL_Keymod mod = SDL_GetModState();
    // Never fire joystick while a Cmd shortcut (e.g. Cmd+Shift+J) is being pressed
    if (mod & KMOD_GUI) {
        return 0;
    }
    int32_t mask = 0;
    if (ks) {
        if (SDL_SCANCODE_UP < numkeys && ks[SDL_SCANCODE_UP])       mask |= 0x01;
        if (SDL_SCANCODE_DOWN < numkeys && ks[SDL_SCANCODE_DOWN])   mask |= 0x02;
        if (SDL_SCANCODE_LEFT < numkeys && ks[SDL_SCANCODE_LEFT])   mask |= 0x04;
        if (SDL_SCANCODE_RIGHT < numkeys && ks[SDL_SCANCODE_RIGHT]) mask |= 0x08;
        if ((SDL_SCANCODE_LALT < numkeys && ks[SDL_SCANCODE_LALT]) ||
            (SDL_SCANCODE_RALT < numkeys && ks[SDL_SCANCODE_RALT]) ||
            (SDL_SCANCODE_LCTRL < numkeys && ks[SDL_SCANCODE_LCTRL]) ||
            (SDL_SCANCODE_RCTRL < numkeys && ks[SDL_SCANCODE_RCTRL]) ||
            (SDL_SCANCODE_RSHIFT < numkeys && ks[SDL_SCANCODE_RSHIFT])) {
            mask |= 0x10;
        }
    }
    if (mod & (KMOD_ALT | KMOD_CTRL | KMOD_RSHIFT)) {
        mask |= 0x10;
    }
    return mask;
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
#if defined(__APPLE__)
    u64x_enable_app_nap();
    g_nswindow = nil;
#endif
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
