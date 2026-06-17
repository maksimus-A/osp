#include "console/console.h"
#include "draw/draw.h"
#include <limine.h>


void console_write(Console* console, const char* string, uint32_t color) {
    while (*string != '\0') {
        console_putc(console, *string, color);
        string++;
    }
}

void console_putc(Console* console, const char c, uint32_t color) {
    // Move cursor down on newline
    if (c == '\n') {
        console->cursor_col = 0;
        console->cursor_row++;
        return;
    }

    // Calculate actual pixels via grid
    int pixel_x = console->margin_x + (console->cursor_col * console->font.width);
    int pixel_y = console->margin_y + (console->cursor_row * (console->font.height + console->line_spacing));
    

    // Write character to position in console
    draw_char(c, &console->font , pixel_x, pixel_y, color, console->framebuffer);
    console->cursor_col++;

    // Line wrap
    if (console->cursor_col >= console->cols) {
        console->cursor_col = 0;
        console->cursor_row++;
    }

    // TODO: Trigger scroll when cursor_row >= rows

}

// Put integer
// void console_puti(Console* console, uint64_t val, uint32_t color) {
//     int pixel_x = console->margin_x + (console->cursor_col * console->font.width);
//     int pixel_y = console->margin_y + (console->cursor_row * (console->font.height + console->line_spacing));

//     //Hmm. values can be 64 bit. Maybe I split it into 4 vals? 
// }