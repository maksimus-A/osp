#pragma once

typedef struct {
    unsigned char (*glyphs)[16];
    int width;
    int height;
} Font;

extern Font default_font;

