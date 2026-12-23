#include "screen.h"
#include "display_info.h"
#include "vga.h"
#include "gfx.h"

#define TEXT_COLS   80
#define TEXT_ROWS   25
#define SOLID_BLOCK 0xDB        /* CP437 full block */

static enum output_mode mode = OUTPUT_TEXT;
static unsigned int g_col = 0, g_row = 0;     /* graphics cursor */

void screen_init(void)
{
    struct display_info d;

    mode = output_current();
    if (mode == OUTPUT_GRAPHICS && display_get(&d))
        gfx_init(&d);
    else
        mode = OUTPUT_TEXT;
}

enum output_mode screen_mode(void)
{
    return mode;
}

unsigned int screen_cols(void)
{
    return mode == OUTPUT_GRAPHICS ? gfx_cols() : TEXT_COLS;
}

unsigned int screen_rows(void)
{
    return mode == OUTPUT_GRAPHICS ? gfx_rows() : TEXT_ROWS;
}

void screen_clear(void)
{
    if (mode == OUTPUT_GRAPHICS) {
        gfx_clear(0);
        g_col = 0;
        g_row = 0;
    } else {
        vga_clear();
    }
}

void screen_set_cursor(unsigned int col, unsigned int row)
{
    if (mode == OUTPUT_GRAPHICS) {
        g_col = col;
        g_row = row;
    } else {
        vga_set_cursor_index(row * TEXT_COLS + col);
    }
}

/* Graphics text: wrap at the right edge, and start over at the top when full */
static void g_newline(void)
{
    g_col = 0;
    g_row++;
    if (g_row >= gfx_rows()) {
        gfx_clear(0);
        g_row = 0;
    }
}

static void g_putchar(char c, unsigned int color)
{
    if (c == '\n') {
        g_newline();
        return;
    }
    gfx_cell(g_col, g_row, c, color);
    g_col++;
    if (g_col >= gfx_cols())
        g_newline();
}

void screen_print(const char *s, unsigned int color)
{
    if (mode == OUTPUT_GRAPHICS) {
        while (*s)
            g_putchar(*s++, color);
    } else {
        vga_cprint(s, (unsigned char)color);
    }
}

void screen_print_udec(unsigned int value, unsigned int color)
{
    char digits[12];
    char out[12];
    int n = 0;
    int k = 0;

    do {
        digits[n++] = (char)('0' + value % 10);
        value /= 10;
    } while (value && n < 11);

    while (n > 0)
        out[k++] = digits[--n];
    out[k] = '\0';

    screen_print(out, color);
}

void screen_fill(unsigned int col, unsigned int row, unsigned int w, unsigned int h,
                 unsigned int color)
{
    if (mode == OUTPUT_GRAPHICS) {
        gfx_fill(col, row, w, h, color);
        return;
    }

    for (unsigned int j = 0; j < h; j++)
        for (unsigned int i = 0; i < w; i++)
            if (col + i < TEXT_COLS && row + j < TEXT_ROWS)
                vga_put_at((row + j) * TEXT_COLS + col + i,
                           SOLID_BLOCK, (unsigned char)color);
}