#include <stdint.h>
#include "fonts/font.h"
#include <limine.h>

void draw_char(char c, Font* font, int x, int y, uint32_t color, struct limine_framebuffer *framebuffer);
void draw_string(const char* string, Font* font, int x, int y, uint32_t color, struct limine_framebuffer *framebuffer);