#include <stdint.h>
#include "fonts/font.h"

typedef struct Position {
    uint32_t x;
    uint32_t y;
} Pos;

typedef struct Size {
    uint32_t width;
    uint32_t height;
} Size;

typedef struct Console {
    uint32_t cols;
    uint32_t rows;
    
    uint32_t cursor_col;
    uint32_t cursor_row;

    uint32_t margin_x;
    uint32_t margin_y;

    uint32_t line_spacing;

    Font font;
    struct limine_framebuffer *framebuffer;
} Console;

void console_write(Console* console, const char* string, uint32_t color);
void console_putc(Console* console, const char c, uint32_t color);
void console_puti(Console* console, uint64_t val, uint32_t color);
void console_putx(Console* console, uint64_t val, uint32_t color);