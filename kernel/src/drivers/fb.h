#ifndef MOS_FB_H
#define MOS_FB_H
#include <stdint.h>
#include <limine.h>

void fb_init(struct limine_framebuffer *fb);
void fb_putpixel(uint32_t x, uint32_t y, uint32_t color);
void fb_clear(uint32_t color);
void fb_scroll(uint32_t px);
uint32_t fb_width(void);
uint32_t fb_height(void);

#endif
