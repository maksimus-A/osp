#define FONT8x16_IMPLEMENTATION
#include "default-font.h"

typedef struct {
    unsigned char (*glyphs)[16];
    int width;
    int height;
} Font;

Font default_font = {
    .glyphs = font8x16,
    .width = 8,
    .height = 16
};