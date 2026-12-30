/*
 * u64x SDK clean-room C99 / 6502 hardware runtime (MIT License).
 *
 * Isolates all 6502 / VIC-II / CIA1 / SID / UCI Target $58 hardware access so
 * transpiled Blood code emits portable C99 and remains backend-independent
 * (Oscar64 today; cc65 / llvm-mos replaceable).
 */
#ifndef U64X_RT_H
#define U64X_RT_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __OSCAR64C__
#pragma region( main, 0x0880, 0x8000, , , {code, data, bss, heap, stack} )
#pragma stacksize(512)
#endif

/* Input bitmask (Port 2 joystick OR keyboard WASD / Arrows / Space) */
#define STD64_INPUT_UP    0x01u
#define STD64_INPUT_DOWN  0x02u
#define STD64_INPUT_LEFT  0x04u
#define STD64_INPUT_RIGHT 0x08u
#define STD64_INPUT_FIRE  0x10u

/* Standard C64 palette indices */
#define STD64_COL_BLACK       0u
#define STD64_COL_WHITE       1u
#define STD64_COL_RED         2u
#define STD64_COL_CYAN        3u
#define STD64_COL_PURPLE      4u
#define STD64_COL_GREEN       5u
#define STD64_COL_BLUE        6u
#define STD64_COL_YELLOW      7u
#define STD64_COL_ORANGE      8u
#define STD64_COL_BROWN       9u
#define STD64_COL_LIGHT_RED   10u
#define STD64_COL_DARK_GREY   11u
#define STD64_COL_GREY        12u
#define STD64_COL_LIGHT_GREEN 13u
#define STD64_COL_LIGHT_BLUE  14u
#define STD64_COL_LIGHT_GREY  15u

/* Active VIC-II bank (Bank 2: $8000-$BFFF, CHARGEN mirror at $9000, 30 KB safe code RAM below) */
#define STD64_VIC_BANK                   2u

/* Ultimate X constants */
#define STD64_SPR_MODE_HIRES_3COLOR      1u
#define STD64_SPR_MODE_MULTICOLOR_7COLOR 2u
#define STD64_TILE_COLOR_BG              0xFFu
#define STD64_TILE_ATTR_HFLIP            0x2000u
#define STD64_TILE_ATTR_VFLIP            0x4000u
#define STD64_TILE_ATTR_ENABLE           0x8000u

/* Hardware register pointers (VIC Bank 2: Screen $8000, Sprites $8400, RAM Charset $A000) */
#define U64X_MMIO(addr) (*(volatile uint8_t *)(uint16_t)(addr))
#define U64X_VIC_BASE   0x8000u
#define U64X_SCREEN_RAM ((volatile uint8_t *)0x8000u)
#define U64X_CHAR_RAM   ((volatile uint8_t *)0xA000u)
#define U64X_COLOR_RAM  ((volatile uint8_t *)0xD800u)
#define U64X_SPR_PTRS   ((volatile uint8_t *)0x83F8u)

/* UCI registers ($DF1C-$DF1F) */
#define U64X_UCI_CTRL   U64X_MMIO(0xDF1Cu)
#define U64X_UCI_CMD    U64X_MMIO(0xDF1Du)
#define U64X_UCI_RESP   U64X_MMIO(0xDF1Eu)
#define U64X_UCI_STATUS U64X_MMIO(0xDF1Fu)

static inline void std64_poke(uint16_t addr, uint8_t val) {
    U64X_MMIO(addr) = val;
}

static inline uint8_t std64_peek(uint16_t addr) {
    return U64X_MMIO(addr);
}

static inline void std64_set_border(uint8_t color) {
    U64X_MMIO(0xD020u) = color;
}

static inline void std64_set_bg(uint8_t color) {
    U64X_MMIO(0xD021u) = color;
}

static void std64_screen_init(uint8_t border, uint8_t bg) {
#ifdef __OSCAR64C__
    __asm { sei }
#endif
    /* Disable CIA1/CIA2 timer IRQs & NMIs cleanly before banking I/O */
    U64X_MMIO(0xDC0Du) = 0x7Fu;
    U64X_MMIO(0xDD0Du) = 0x7Fu;
    /* Bank out BASIC ROM, keep I/O + KERNAL (or clean-room stub) active */
    U64X_MMIO(0x0001u) = 0x36u;
    /* Select VIC-II Bank 2 ($8000-$BFFF): CIA2 DDRA bits 0..1 out, PRA bits 0..1 = 01 */
    U64X_MMIO(0xDD02u) |= 0x03u;
    U64X_MMIO(0xDD00u) = (uint8_t)((U64X_MMIO(0xDD00u) & 0xFCu) | 0x01u);
    /* Standard 40x25 text screen at $8000 (offset $0000), CHARGEN ROM mirror at $9000 ($1000) */
    U64X_MMIO(0xD011u) = 0x1Bu;
    U64X_MMIO(0xD016u) = 0x08u;
    U64X_MMIO(0xD018u) = 0x04u;
    U64X_MMIO(0xD015u) = 0x00u; /* sprites off initially */
    U64X_MMIO(0xD010u) = 0x00u;
    U64X_MMIO(0xD017u) = 0x00u;
    U64X_MMIO(0xD01Cu) = 0x00u;
    U64X_MMIO(0xD01Du) = 0x00u;
    U64X_MMIO(0xD01Bu) = 0x00u;
    U64X_MMIO(0xD020u) = border;
    U64X_MMIO(0xD021u) = bg;
    /* Clear SID volume on */
    U64X_MMIO(0xD418u) = 0x0Fu;
}

static void std64_screen_clear(uint8_t ch, uint8_t color) {
    for (uint16_t i = 0; i < 1000u; ++i) {
        U64X_SCREEN_RAM[i] = ch;
        U64X_COLOR_RAM[i] = color;
    }
}

static void std64_screen_put(uint8_t col, uint8_t row, uint8_t ch, uint8_t color) {
    uint16_t idx = (uint16_t)row * 40u + (uint16_t)col;
    U64X_SCREEN_RAM[idx] = ch;
    U64X_COLOR_RAM[idx] = color;
}

/*
 * Copy glyphs 0..63 (A-Z, 0-9, punctuation) from hardware CHARGEN ROM ($D000 via
 * $01=$32) into VIC Bank 2 RAM charset at $A000-$A7FF and point VIC-II ($D018=$08)
 * at it, leaving codes 64..255 free for 192 custom C64 8x8 fallback tiles.
 */
static void std64_charset_init_ram(void) {
    const volatile uint8_t *rom = (const volatile uint8_t *)0xD000u;
    U64X_MMIO(0x0001u) = 0x32u; /* expose CHARGEN ROM at $D000 (IRQs already disabled) */
    for (uint16_t i = 0; i < 512u; ++i) {
        U64X_CHAR_RAM[i] = rom[i];
    }
    U64X_MMIO(0x0001u) = 0x36u; /* restore I/O at $D000 */
    for (uint16_t i = 512u; i < 2048u; ++i) {
        U64X_CHAR_RAM[i] = 0u;
    }
    /* Screen at Bank 2 + $0000 ($8000), custom RAM charset at Bank 2 + $2000 ($A000) */
    U64X_MMIO(0xD018u) = 0x08u;
}

static void std64_charset_set_glyph(uint8_t ch, const uint8_t *data) {
    volatile uint8_t *dst = U64X_CHAR_RAM + ((uint16_t)ch << 3u);
    for (uint8_t i = 0; i < 8u; ++i) {
        dst[i] = data[i];
    }
}

static void std64_wait_vblank(void) {
    while (U64X_MMIO(0xD012u) != 250u) {}
    while (U64X_MMIO(0xD012u) == 250u) {}
}

/*
 * Read combined Port 2 joystick ($DC00) + C64 keyboard matrix (WASD + Space)
 * directly from CIA1 without relying on KERNAL IRQs.
 */
static uint8_t std64_read_input(void) {
    uint8_t out = 0u;
    /* Read Port 2 joystick (active-low on $DC00 when DDRA = $00) */
    U64X_MMIO(0xDC02u) = 0x00u;
    U64X_MMIO(0xDC03u) = 0x00u;
    uint8_t joy = (uint8_t)(~U64X_MMIO(0xDC00u));
    if (joy & 0x01u) out |= STD64_INPUT_UP;
    if (joy & 0x02u) out |= STD64_INPUT_DOWN;
    if (joy & 0x04u) out |= STD64_INPUT_LEFT;
    if (joy & 0x08u) out |= STD64_INPUT_RIGHT;
    if (joy & 0x10u) out |= STD64_INPUT_FIRE;

    /* Scan keyboard matrix rows: DDRA = $FF (output), DDRB = $00 (input) */
    U64X_MMIO(0xDC02u) = 0xFFu;
    U64X_MMIO(0xDC03u) = 0x00u;

    /* Row 1 ($FD): W = bit 1 (0x02), A = bit 2 (0x04), S = bit 5 (0x20) */
    U64X_MMIO(0xDC00u) = 0xFDu;
    uint8_t r1 = (uint8_t)(~U64X_MMIO(0xDC01u));
    if (r1 & 0x02u) out |= STD64_INPUT_UP;
    if (r1 & 0x04u) out |= STD64_INPUT_LEFT;
    if (r1 & 0x20u) out |= STD64_INPUT_DOWN;

    /* Row 2 ($FB): D = bit 2 (0x04) */
    U64X_MMIO(0xDC00u) = 0xFBu;
    uint8_t r2 = (uint8_t)(~U64X_MMIO(0xDC01u));
    if (r2 & 0x04u) out |= STD64_INPUT_RIGHT;

    /* Row 7 ($7F): Space = bit 4 (0x10) */
    U64X_MMIO(0xDC00u) = 0x7Fu;
    uint8_t r7 = (uint8_t)(~U64X_MMIO(0xDC01u));
    if (r7 & 0x10u) out |= STD64_INPUT_FIRE;

    /* Row 0 ($FE): CRSR DN = bit 7 (0x80), CRSR RT = bit 2 (0x04) */
    U64X_MMIO(0xDC00u) = 0xFEu;
    uint8_t r0 = (uint8_t)(~U64X_MMIO(0xDC01u));
    if (r0 & 0x04u) out |= STD64_INPUT_RIGHT;
    if (r0 & 0x80u) out |= STD64_INPUT_DOWN;

    /* Restore DDRA idle */
    U64X_MMIO(0xDC00u) = 0xFFu;
    U64X_MMIO(0xDC02u) = 0x00u;
    return out;
}

static void std64_sprite_copy_63(uint8_t ptr, const uint8_t *data) {
    volatile uint8_t *dst = (volatile uint8_t *)(U64X_VIC_BASE + ((uint16_t)ptr << 6u));
    for (uint8_t i = 0; i < 63u; ++i) {
        dst[i] = data[i];
    }
}

static inline void std64_sprite_set_ptr(uint8_t slot, uint8_t ptr) {
    U64X_SPR_PTRS[slot & 7u] = ptr;
}

static void std64_sprite_set_pos(uint8_t slot, uint16_t x, uint8_t y) {
    uint8_t s = slot & 7u;
    uint8_t bit = (uint8_t)(1u << s);
    U64X_MMIO(0xD000u + (uint16_t)(s << 1u)) = (uint8_t)(x & 0xFFu);
    U64X_MMIO(0xD001u + (uint16_t)(s << 1u)) = y;
    if (x & 0x0100u) {
        U64X_MMIO(0xD010u) |= bit;
    } else {
        U64X_MMIO(0xD010u) &= (uint8_t)(~bit);
    }
}

static inline void std64_sprite_set_color(uint8_t slot, uint8_t color) {
    U64X_MMIO(0xD027u + (slot & 7u)) = color;
}

static inline void std64_sprite_set_multicolor(uint8_t mask, uint8_t mc0, uint8_t mc1) {
    U64X_MMIO(0xD01Cu) = mask;
    U64X_MMIO(0xD025u) = mc0;
    U64X_MMIO(0xD026u) = mc1;
}

static inline void std64_sprite_enable(uint8_t mask) {
    U64X_MMIO(0xD015u) = mask;
}

static inline void std64_sprite_expand(uint8_t x_mask, uint8_t y_mask) {
    U64X_MMIO(0xD01Du) = x_mask;
    U64X_MMIO(0xD017u) = y_mask;
}

static inline uint8_t std64_sprite_collisions(void) {
    return U64X_MMIO(0xD01Eu);
}

static void std64_sfx_beep(uint8_t freq_hi, uint8_t wave) {
    U64X_MMIO(0xD418u) = 0x0Fu; /* master volume max */
    U64X_MMIO(0xD404u) = 0x00u; /* gate off to retrigger ADSR */
    U64X_MMIO(0xD400u) = 0x00u;
    U64X_MMIO(0xD401u) = freq_hi;
    U64X_MMIO(0xD402u) = 0x00u;
    U64X_MMIO(0xD403u) = 0x08u; /* 50% pulse width (PW=0 silences pulse wave!) */
    U64X_MMIO(0xD405u) = 0x08u; /* fast attack, medium decay */
    U64X_MMIO(0xD406u) = 0x00u; /* sustain 0, crisp decay */
    U64X_MMIO(0xD404u) = (uint8_t)(wave | 0x01u); /* gate on */
}

/* Crisp laser pew on SID Voice 2 (pulse 50% duty, short punchy decay) */
static void std64_sfx_laser(void) {
    U64X_MMIO(0xD418u) = 0x0Fu;
    U64X_MMIO(0xD40Bu) = 0x00u; /* Voice 2 gate off */
    U64X_MMIO(0xD407u) = 0x00u;
    U64X_MMIO(0xD408u) = 0x48u; /* high sci-fi laser pitch */
    U64X_MMIO(0xD409u) = 0x00u;
    U64X_MMIO(0xD40Au) = 0x06u; /* bright narrow pulse width */
    U64X_MMIO(0xD40Cu) = 0x06u; /* instant attack, snappy decay */
    U64X_MMIO(0xD40Du) = 0x00u;
    U64X_MMIO(0xD40Bu) = 0x41u; /* pulse + gate on */
}

/* Punchy enemy kill pop/burst on SID Voice 1 (noise) */
static void std64_sfx_hit(void) {
    U64X_MMIO(0xD418u) = 0x0Fu;
    U64X_MMIO(0xD404u) = 0x00u; /* Voice 1 gate off */
    U64X_MMIO(0xD400u) = 0x00u;
    U64X_MMIO(0xD401u) = 0x24u; /* crisp mid-high crunch */
    U64X_MMIO(0xD405u) = 0x08u; /* instant attack, punchy decay */
    U64X_MMIO(0xD406u) = 0x04u; /* short release tail */
    U64X_MMIO(0xD404u) = 0x81u; /* noise waveform + gate on */
}

/* Booming noise explosion on SID Voice 3 */
static void std64_sfx_explode(void) {
    U64X_MMIO(0xD418u) = 0x0Fu;
    U64X_MMIO(0xD412u) = 0x00u; /* Voice 3 gate off */
    U64X_MMIO(0xD40Eu) = 0x00u;
    U64X_MMIO(0xD40Fu) = 0x0Eu; /* deep low-frequency noise rumble */
    U64X_MMIO(0xD413u) = 0x0Bu; /* instant attack, long boom decay */
    U64X_MMIO(0xD414u) = 0x08u; /* sustain 0, long tail release */
    U64X_MMIO(0xD412u) = 0x81u; /* noise waveform + gate on */
}

/* --- Clean-room UCI Target $58 ('X') protocol helpers --- */

static volatile uint8_t u64x_mmio_sink;

static uint8_t u64x_uci_finish_status0(void) {
    U64X_UCI_CTRL = 0x01u; /* PUSH_CMD */
    while (U64X_UCI_CTRL & 0x80u) {
        u64x_mmio_sink = U64X_UCI_RESP;
    }
    uint8_t st0 = 0u;
    if (U64X_UCI_CTRL & 0x40u) {
        st0 = U64X_UCI_STATUS;
    }
    while (U64X_UCI_CTRL & 0x40u) {
        u64x_mmio_sink = U64X_UCI_STATUS;
    }
    U64X_UCI_CTRL = 0x02u; /* DATA_ACC */
    return st0;
}

/* Set a standard palette color (0..15) via UCI Target $04 ($53); no-op on stock C64. */
static void std64_uci_set_std_color(uint8_t idx, uint8_t r, uint8_t g, uint8_t b) {
    if (U64X_UCI_CMD != 0xC9u) {
        return;
    }
    U64X_UCI_CMD = 0x04u;
    U64X_UCI_CMD = 0x53u; /* CTRL_CMD_SET_PALETTE_COLOR */
    U64X_UCI_CMD = idx;
    U64X_UCI_CMD = r;
    U64X_UCI_CMD = g;
    U64X_UCI_CMD = b;
    (void)u64x_uci_finish_status0();
}

static bool std64_xmode_probe(void) {
    if (U64X_UCI_CMD != 0xC9u) {
        return false;
    }
    U64X_UCI_CMD = 0x58u;
    U64X_UCI_CMD = 0x01u; /* X_CMD_IDENTIFY */
    return u64x_uci_finish_status0() == (uint8_t)'0';
}

static void std64_xmode_enable(bool on) {
    U64X_UCI_CMD = 0x58u;
    U64X_UCI_CMD = 0x02u;
    U64X_UCI_CMD = on ? 1u : 0u;
    (void)u64x_uci_finish_status0();
}

static void std64_xmode_set_ext_color(uint8_t idx, uint8_t r, uint8_t g, uint8_t b) {
    U64X_UCI_CMD = 0x58u;
    U64X_UCI_CMD = 0x10u;
    U64X_UCI_CMD = idx;
    U64X_UCI_CMD = r;
    U64X_UCI_CMD = g;
    U64X_UCI_CMD = b;
    (void)u64x_uci_finish_status0();
}

static void std64_xmode_set_sprite_palette(
    uint8_t pal, uint8_t c1, uint8_t c2, uint8_t c3,
    uint8_t c4, uint8_t c5, uint8_t c6, uint8_t c7
) {
    U64X_UCI_CMD = 0x58u;
    U64X_UCI_CMD = 0x20u;
    U64X_UCI_CMD = pal;
    U64X_UCI_CMD = c1;
    U64X_UCI_CMD = c2;
    U64X_UCI_CMD = c3;
    U64X_UCI_CMD = c4;
    U64X_UCI_CMD = c5;
    U64X_UCI_CMD = c6;
    U64X_UCI_CMD = c7;
    (void)u64x_uci_finish_status0();
}

static void std64_xmode_bind_sprite(
    uint8_t bank, uint8_t ptr, uint8_t mode, uint8_t pal, const uint8_t *data
) {
    U64X_UCI_CMD = 0x58u;
    U64X_UCI_CMD = 0x30u;
    U64X_UCI_CMD = bank;
    U64X_UCI_CMD = ptr;
    U64X_UCI_CMD = mode;
    U64X_UCI_CMD = pal;
    for (uint8_t i = 0; i < 126u; ++i) {
        U64X_UCI_CMD = data[i];
    }
    (void)u64x_uci_finish_status0();
}

static void std64_xmode_set_tile_palette(
    uint8_t pal, uint8_t c0, uint8_t c1, uint8_t c2, uint8_t c3
) {
    U64X_UCI_CMD = 0x58u;
    U64X_UCI_CMD = 0x40u;
    U64X_UCI_CMD = pal;
    U64X_UCI_CMD = c0;
    U64X_UCI_CMD = c1;
    U64X_UCI_CMD = c2;
    U64X_UCI_CMD = c3;
    (void)u64x_uci_finish_status0();
}

static void std64_xmode_set_tile(uint16_t tile_id, const uint8_t *data) {
    U64X_UCI_CMD = 0x58u;
    U64X_UCI_CMD = 0x41u;
    U64X_UCI_CMD = (uint8_t)(tile_id & 0xFFu);
    U64X_UCI_CMD = (uint8_t)(tile_id >> 8u);
    for (uint8_t i = 0; i < 16u; ++i) {
        U64X_UCI_CMD = data[i];
    }
    (void)u64x_uci_finish_status0();
}

static void std64_xmode_set_tile_cell(uint8_t col, uint8_t row, uint16_t attr) {
    uint16_t cell = (uint16_t)row * 40u + (uint16_t)col;
    U64X_UCI_CMD = 0x58u;
    U64X_UCI_CMD = 0x50u;
    U64X_UCI_CMD = (uint8_t)(cell & 0xFFu);
    U64X_UCI_CMD = (uint8_t)(cell >> 8u);
    U64X_UCI_CMD = (uint8_t)(attr & 0xFFu);
    U64X_UCI_CMD = (uint8_t)(attr >> 8u);
    (void)u64x_uci_finish_status0();
}

#endif /* U64X_RT_H */
