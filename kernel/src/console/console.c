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
void console_puti(Console* console, uint64_t val, uint32_t color) {

    // Keep array of 20 digits (maximum digits in 2 ^ 64).
    int digit_array[20] = {0};

    // Convert to base 10
    int i = 19;
    while (val / 10 != 0 && i >= 0) {
        int remainder = val % 10;
        digit_array[i] = remainder;

        val = val / 10;
        i--;
    }
    digit_array[i] = val;

    // Print integer
    char found_first = 0;
    for (int j = 0; j < 20; j++) {
        // Find first value
        if (digit_array[j] == 0 && !found_first) continue;
        else found_first = 1;

        uint8_t offset = 48;
        console_putc(console, digit_array[j] + offset, color);
        
    }
}

// Write hexadecimal value to screen.
void console_putx(Console* console, uint64_t val, uint32_t color) {

    // Keep array of 16 digits (maximum digits in 2 ^ 64).
    int digit_array[16] = {0};

    // Convert to base 10
    int i = 15;
    while (val / 16 != 0 && i >= 0) {
        int remainder = val % 16;
        digit_array[i] = remainder;

        val = val / 16;
        i--;
    }
    digit_array[i] = val;

    // Print '0x' first
    console_putc(console, '0', color);
    console_putc(console, 'x', color);

    // Print integer
    char found_first = 0;
    for (int j = 0; j < 16; j++) {
        // Find first value
        if (digit_array[j] == 0 && !found_first) continue;
        else found_first = 1;

        uint8_t offset;
        if (digit_array[j] > 9) {
            offset = 87;
        }
        else {
            offset = 48;
        }
        console_putc(console, digit_array[j] + offset, color);
        
    }
}