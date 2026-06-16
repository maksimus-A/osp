#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <limine.h>

// Personal includes
#define LENGTH(x) (sizeof(x) / sizeof((x)[0]))

// Fonts
#include "../fonts/font.h"
#include "../colors/colors.h"

// Set the base revision to 6, this is recommended as this is the latest
// base revision described by the Limine boot protocol specification.
// See specification for further info.

__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);

// The Limine requests can be placed anywhere, but it is important that
// the compiler does not optimise them away, so, usually, they should
// be made volatile or equivalent, _and_ they should be accessed at least
// once or marked as used with the "used" attribute as done here.

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0
};

// Finally, define the start and end markers for the Limine requests.
// These can also be moved anywhere, to any .c file, as seen fit.

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;

// Halt and catch fire function.
static void hcf(void) {
    for (;;) {
#if defined (__x86_64__)
        asm ("hlt");
#elif defined (__aarch64__) || defined (__riscv)
        asm ("wfi");
#elif defined (__loongarch64)
        asm ("idle 0");
#endif
    }
}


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
void draw_string(char* string, Font* font, int x, int y, uint32_t color, struct limine_framebuffer *framebuffer) {
    int offset = x;

    while (*string != '\0') {
        draw_char(*string, font, offset, y, color, framebuffer);
        offset += font->width;
        string++;
    }
}


// The following will be our kernel's entry point.
// If renaming kmain() to something else, make sure to change the
// linker script accordingly.
void kmain(void) {

    // Customizations/selections
    // FONT
    Font font = default_font;


    // Ensure the bootloader actually understands our base revision (see spec).
    if (LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false) {
        hcf();
    }

    // Ensure we got a framebuffer.
    if (framebuffer_request.response == NULL
     || framebuffer_request.response->framebuffer_count < 1) {
        hcf();
    }

    // Fetch the first framebuffer.
    struct limine_framebuffer *framebuffer = framebuffer_request.response->framebuffers[0];

    // Print a nice pattern to screen as an example.
    // Note: we assume the framebuffer model is RGB with 32-bit pixels.
    volatile uint32_t *fb_ptr = framebuffer->address;


    // Clear screen to black
    for (size_t i = 0; i < (framebuffer->pitch / 4) * framebuffer->height; i++) {
        fb_ptr[i] = 0x000000;
    }

    // Draw test string
    draw_string("Hello, Kernel!", &font, 20, 10, WHITE, framebuffer);

    // We're done, just hang...
    hcf();
}

