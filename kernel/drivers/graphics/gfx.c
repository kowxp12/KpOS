#include "gfx.h"
#include "kfont.h"

#define CELL_W 8
#define CELL_H 16

static volatile unsigned int *fb = 0;
static unsigned int per_row = 0;        /* pixels per row, including padding */
static unsigned int px_w = 0, px_h = 0;
static unsigned int cols = 0, rows = 0;

/* Standard VGA palette as 0xRRGGBB */
static const unsigned int palette[16] = {
    0x000000, 0x0000AA, 0x00AA00, 0x00AAAA,
    0xAA0000, 0xAA00AA, 0xAA5500, 0xAAAAAA,
    0x555555, 0x5555FF, 0x55FF55, 0x55FFFF,
    0xFF5555, 0xFF55FF, 0xFFFF55, 0xFFFFFF,
};

void gfx_init(const struct display_info *d)
{
    fb = (volatile unsigned int *)(unsigned int)d->addr;
    per_row = d->pitch / 4;
    px_w = d->width;
    px_h = d->height;
    cols = px_w / CELL_W;
    rows = px_h / CELL_H;
}

unsigned int gfx_cols(void)
{
    return cols;
}

unsigned int gfx_rows(void)
{
    return rows;
}

unsigned int gfx_rgb(unsigned int index)
{
    return palette[index & 15];
}

/* Fill a rectangle in pixels, clipped to the screen */
static void fill_px(unsigned int x, unsigned int y, unsigned int w, unsigned int h,
                    unsigned int rgb)
{
    for (unsigned int j = y; j < y + h && j < px_h; j++)
        for (unsigned int i = x; i < x + w && i < px_w; i++)
            fb[j * per_row + i] = rgb;
}

void gfx_clear(unsigned int index)
{
    fill_px(0, 0, px_w, px_h, palette[index & 15]);
}

void gfx_fill(unsigned int col, unsigned int row, unsigned int w, unsigned int h,
              unsigned int index)
{
    fill_px(col * CELL_W, row * CELL_H, w * CELL_W, h * CELL_H, palette[index & 15]);
}

void gfx_cell(unsigned int col, unsigned int row, char c, unsigned int index)
{
    if (col >= cols || row >= rows)
        return;

    unsigned int x = col * CELL_W;
    unsigned int y = row * CELL_H;
    unsigned int fg = palette[index & 15];
    const unsigned char *glyph = &kfont[(unsigned char)c * CELL_H];

    /* Each glyph byte is one row, leftmost pixel in the high bit.
       Set bits use the text color, clear bits use black. */
    for (unsigned int r = 0; r < CELL_H; r++) {
        unsigned char bits = glyph[r];
        for (unsigned int b = 0; b < CELL_W; b++) {
            unsigned int rgb = (bits & (0x80 >> b)) ? fg : 0x000000;
            fb[(y + r) * per_row + (x + b)] = rgb;
        }
    }
}

/* Move the picture up by n character rows, and fill the gap at the bottom */
void gfx_scroll_up(unsigned int n, unsigned int index)
{
    unsigned int dy = n * CELL_H;

    if (dy >= px_h) {
        gfx_clear(index);
        return;
    }
    for (unsigned int y = 0; y + dy < px_h; y++)
        for (unsigned int x = 0; x < px_w; x++)
            fb[y * per_row + x] = fb[(y + dy) * per_row + x];
    fill_px(0, px_h - dy, px_w, dy, palette[index & 15]);
}

/* A 2-pixel line under one character cell, used as the cursor */
void gfx_underline(unsigned int col, unsigned int row, unsigned int index)
{
    fill_px(col * CELL_W, row * CELL_H + CELL_H - 2, CELL_W, 2, palette[index & 15]);
}