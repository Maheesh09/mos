#include <stdint.h>
#include "drivers/fb.h"
#include "drivers/console.h"

extern unsigned char font_psf[];   // from font_data.c

static const uint8_t *glyphs;
static uint32_t glyph_w, glyph_h, glyph_bytes, row_bytes;
static uint32_t cols, rows, cx, cy;          // screen size and cursor, in characters
static uint32_t fg = 0xDDDDDD, bg = 0x000000;

static void font_init(void) {
    if (font_psf[0] == 0x36 && font_psf[1] == 0x04) {   // PSF1
        glyph_h = font_psf[3];
        glyph_w = 8;
        glyph_bytes = glyph_h;
        glyphs = font_psf + 4;
    } else {                                            // PSF2
        uint32_t *h = (uint32_t *)font_psf;
        glyphs = font_psf + h[2];   // header size
        glyph_bytes = h[5];
        glyph_h = h[6];
        glyph_w = h[7];
    }
    row_bytes = (glyph_w + 7) / 8;
}

static void draw_char(char c, uint32_t col, uint32_t row) {
    const uint8_t *g = glyphs + (uint8_t)c * glyph_bytes;
    uint32_t px = col * glyph_w, py = row * glyph_h;
    for (uint32_t y = 0; y < glyph_h; y++) {
        const uint8_t *line = g + y * row_bytes;
        for (uint32_t x = 0; x < glyph_w; x++) {
            int on = line[x / 8] & (0x80 >> (x % 8));
            fb_putpixel(px + x, py + y, on ? fg : bg);
        }
    }
}

void console_init(void) {
    font_init();
    cols = fb_width() / glyph_w;
    rows = fb_height() / glyph_h;
    cx = cy = 0;
    fb_clear(bg);
}

void console_putc(char c) {
    if (c == '\n') { cx = 0; cy++; }
    else if (c == '\r') { cx = 0; }
    else if (c == '\b') { if (cx > 0) { cx--; draw_char(' ', cx, cy); } }
    else {
        draw_char(c, cx, cy);
        if (++cx >= cols) { cx = 0; cy++; }   // wrap at the right edge
    }
    if (cy >= rows) {                          // past the bottom: scroll
        fb_scroll(glyph_h);
        cy = rows - 1;
    }
}

void console_puts(const char *s) {
    while (*s) console_putc(*s++);
}
