#include "tools.h"
#include "ps2mouse.h"
#include "shell.h"
#include "screen.h"
#include "irq.h"
#include "util.h"

#define WATCH_SECS   10
#define OVERLAY_ROW  0
#define OVERLAY_COL  52
#define OVERLAY_FG   0x0E       /* yellow on black */

static unsigned int put_char(unsigned int col, char c)
{
    screen_put_at(OVERLAY_ROW * 80 + col, c, OVERLAY_FG);
    return col + 1;
}

static unsigned int put_text(unsigned int col, const char *s)
{
    while (*s)
        col = put_char(col, *s++);
    return col;
}

/* Right-aligned number in a fixed width, so old digits are always overwritten */
static unsigned int put_num(unsigned int col, unsigned int v, unsigned int width)
{
    char buf[12];
    int n = 0;

    do {
        buf[n++] = (char)('0' + v % 10);
        v /= 10;
    } while (v && n < 11);

    for (unsigned int pad = n; pad < width; pad++)
        col = put_char(col, ' ');
    while (n > 0)
        col = put_char(col, buf[--n]);
    return col;
}

/* The cell under the pointer, so it can be put back when the pointer moves */
static int has_saved = 0;
static unsigned int saved_idx = 0;
static unsigned short saved_cell = 0;

/* Pointer = the cell with its foreground and background colors swapped */
static unsigned short inverted(unsigned short cell)
{
    unsigned char attr = (unsigned char)(cell >> 8);
    unsigned char swapped = (unsigned char)(((attr & 0x0F) << 4) | ((attr >> 4) & 0x0F));
    return (unsigned short)((swapped << 8) | (cell & 0xFF));
}

static void draw_overlay(void)
{
    struct mouse_state s;
    ps2mouse_get(&s);

    /* 1. Put back the cell the pointer covered last frame */
    if (has_saved)
        screen_write_cell(saved_idx, saved_cell);

    /* 2. Draw the readout (it may overwrite cells, which is fine) */
    unsigned int c = OVERLAY_COL;
    c = put_text(c, "X:");
    c = put_num(c, (unsigned int)s.x, 2);
    c = put_text(c, " Y:");
    c = put_num(c, (unsigned int)s.y, 2);
    c = put_text(c, " B:");
    c = put_char(c, (s.buttons & 1) ? 'L' : '-');
    c = put_char(c, (s.buttons & 2) ? 'R' : '-');
    c = put_char(c, (s.buttons & 4) ? 'M' : '-');
    c = put_text(c, " P:");
    put_num(c, s.packets, 5);

    /* 3. Save what is now at the pointer position, then draw the pointer */
    unsigned int idx = (unsigned int)s.y * 80 + (unsigned int)s.x;
    saved_idx = idx;
    saved_cell = screen_read_cell(idx);
    has_saved = 1;
    screen_write_cell(idx, inverted(saved_cell));
}

void cmd_mouse(int argc, char **argv)
{
    struct mouse_state s;

    if (argc >= 2 && str_eq(argv[1], "watch")) {
        screen_print("Move and click the mouse for 10 seconds. Space ends early.\n");
        has_saved = 0;
        shell_watch(' ', WATCH_SECS * TICKS_PER_SEC, draw_overlay);
        screen_print("Watch ended.\n");
        return;
    }

    if (!ps2mouse_get(&s)) {
        screen_wprint("Mouse: not found\n");
        return;
    }

    screen_print("Mouse: ready\n");
    screen_print("Position: column ");
    print_udec((unsigned int)s.x);
    screen_print(", row ");
    print_udec((unsigned int)s.y);
    screen_putchar('\n');
    screen_print("Packets received: ");
    print_udec(s.packets);
    screen_putchar('\n');
    screen_print("Try: mouse watch\n");
}