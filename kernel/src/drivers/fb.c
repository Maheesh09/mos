#include "drivers/fb.h"
#include "lib/string.h"

static uint8_t *base;
static uint32_t width, height, pitch;

void fb_init(struct limine_framebuffer *fb) {
    base = (uint8_t *)fb->address;
    width = fb->width;
    height = fb->height;
    pitch = fb->pitch;   // bytes per row, can be more than width * 4
}

void fb_putpixel(uint32_t x, uint32_t y, uint32_t color) {
    if (x >= width || y >= height) return;  // never write outside the screen
    *(uint32_t *)(base + y * pitch + x * 4) = color;
}

void fb_clear(uint32_t color) {
    for (uint32_t y = 0; y < height; y++)
        for (uint32_t x = 0; x < width; x++)
            fb_putpixel(x, y, color);
}

// Move everything up by px rows and blank the bottom
void fb_scroll(uint32_t px) {
    memmove(base, base + px * pitch, (height - px) * pitch);
    memset(base + (height - px) * pitch, 0, px * pitch);
}

uint32_t fb_width(void)  { return width; }
uint32_t fb_height(void) { return height; }
