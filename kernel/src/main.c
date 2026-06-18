#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <limine.h>

// Personal includes
#define LENGTH(x) (sizeof(x) / sizeof((x)[0]))

// Fonts
#include "fonts/font.h"
#include "colors/colors.h"

// Draw functions
#include "draw/draw.h"
// Console
#include "console/console.h"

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
    struct limine_framebuffer *fb= framebuffer_request.response->framebuffers[0];

    // Print a nice pattern to screen as an example.
    // Note: we assume the framebuffer model is RGB with 32-bit pixels.
    volatile uint32_t *fb_ptr = fb->address;

    uint32_t margin_x = default_font.width * 1;
    uint32_t margin_y = default_font.height * 1;
    uint32_t line_spacing = 1;

    Console console = {
        .cols = (fb->width - (margin_x * 2)) / default_font.width,
        .rows = (fb->height - (margin_y * 2)) / default_font.height + line_spacing,
        .cursor_col = 0,
        .cursor_row = 0,
        .font = default_font,
        .margin_x = margin_x,
        .margin_y = margin_y,
        .line_spacing = line_spacing,
        .framebuffer = fb
    };

    // Clear screen to black
    for (size_t i = 0; i < (fb->pitch / 4) * fb->height; i++) {
        fb_ptr[i] = 0x000000;
    }

    console_write(&console, "Hello, Kernel!\n", WHITE);

    console_write(&console, "Initialized framebuffer.\n", WHITE);
    console_write(&console, "Frame size: ", WHITE);
    console_puti(&console, (uint64_t)fb->width, WHITE);
    console_write(&console, "x", WHITE);
    console_puti(&console, (uint64_t)fb->height, WHITE);

    console_write(&console, "\nGrid size: ", WHITE);
    console_puti(&console, (uint64_t)console.cols, WHITE);
    console_write(&console, "x", WHITE);
    console_puti(&console, (uint64_t)console.rows, WHITE);

    // We're done, just hang...
    hcf();
}

