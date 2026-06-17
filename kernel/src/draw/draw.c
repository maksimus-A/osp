#include <stdint.h>
#include <limine.h>

#define FONT8x16_IMPLEMENTATION
#include "fonts/default-font.h"
#include "fonts/font.h"


Font default_font = {
    .glyphs = font8x16,
    .width = 8,
    .height = 16
};

void draw_char(char c, Font* font, int x, int y, uint32_t color, struct limine_framebuffer *framebuffer) {
    volatile uint32_t *fb_ptr = framebuffer->address;
    int pitch_in_pixels = framebuffer->pitch / 4;

    unsigned char* glyph = font->glyphs[(unsigned char)c];

    for (int row = 0; row < 16; row++) { // 16 pixels high
        for (int col = 0; col < 8; col++) { // 8 bits in each row?

            if ((glyph[row] >> (7 - col)) & 1) {
                int pixel_x = x + col;
                int pixel_y = y + row;

                fb_ptr[(pixel_y * pitch_in_pixels) + pixel_x] = color;
            }
        }
    }
}

// Draws a string starting from (x, y), with characters always 8 pixels apart.
void draw_string(const char* string, Font* font, int x, int y, uint32_t color, struct limine_framebuffer *framebuffer) {
    int offset = x;

    while (*string != '\0') {
        draw_char(*string, font, offset, y, color, framebuffer);
        offset += font->width;
        string++;
    }
}