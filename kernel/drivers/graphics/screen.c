#include "screen.h"
#include "display_info.h"
#include "io.h"
#include "gfx.h"

#define TEXT_COLS    80
#define TEXT_ROWS    25
#define INVALID      0xFFFFFFFFu
#define SOLID_BLOCK  0xDB

/* ---- The two backends: the only code that touches the hardware ---- */

struct backend {
    void (*draw)(unsigned int col, unsigned int row, char c, unsigned char fg);
    void (*clear)(void);
    void (*scroll)(void);
    void (*cursor)(unsigned int col, unsigned int row, int on);
};

static void text_draw(unsigned int col, unsigned int row, char c, unsigned char fg)
{
    vga_put_at(row * TEXT_COLS + col, c, fg);
}

static void text_clear(void)
{
    for (unsigned int i = 0; i < TEXT_COLS * TEXT_ROWS; i++)
        vga_put_at(i, ' ', 0x0F);
}

static void text_scroll(void)
{
    for (unsigned int i = 0; i + TEXT_COLS < TEXT_COLS * TEXT_ROWS; i++)
        vga_write_cell(i, vga_read_cell(i + TEXT_COLS));
    for (unsigned int i = TEXT_COLS * (TEXT_ROWS - 1); i < TEXT_COLS * TEXT_ROWS; i++)
        vga_put_at(i, ' ', 0x0F);
}

/* Program the VGA hardware cursor directly, so vga.c's own position is never used */
static void hw_cursor_move(unsigned int index)
{
    outb(0x3D4, 0x0F);
    outb(0x3D5, index & 0xFF);
    outb(0x3D4, 0x0E);
    outb(0x3D5, (index >> 8) & 0xFF);
}

static void hw_cursor_show(int on)
{
    outb(0x3D4, 0x0A);
    unsigned char v = inb(0x3D5);
    outb(0x3D5, on ? (v & ~0x20) : (v | 0x20));
}

static void text_cursor(unsigned int col, unsigned int row, int on)
{
    hw_cursor_move(row * TEXT_COLS + col);
    hw_cursor_show(on);
}

static const struct backend text_backend = {
    text_draw, text_clear, text_scroll, text_cursor
};

static void gfx_draw(unsigned int col, unsigned int row, char c, unsigned char fg)
{
    gfx_cell(col, row, c, fg);
}

static void gfx_clear_all(void)
{
    gfx_clear(0);
}

static void gfx_scroll(void)
{
    gfx_scroll_up(1, 0);
}

static void gfx_cursor(unsigned int col, unsigned int row, int on)
{
    if (on)
        gfx_underline(col, row, 15);
}

static const struct backend gfx_backend = {
    gfx_draw, gfx_clear_all, gfx_scroll, gfx_cursor
};

/* ---- Shared state ---- */

static const struct backend *be = &text_backend;   /* chosen once, in screen_init */
static enum output_mode mode = OUTPUT_TEXT;
static unsigned int cols = TEXT_COLS;
static unsigned int rows = TEXT_ROWS;
static unsigned int cur_row = 0, cur_col = 0;
static unsigned char color = 0x0F;
static unsigned int scroll_count = 0;
static unsigned int drawn = INVALID;        /* graphics: cell with the cursor underline */
static int error_seen = 0;
static int cursor_visible = 1;
static int blink_phase = 1;     /* 1 = cursor shown, 0 = hidden (blink off) */

/* Graphics only: what each cell currently shows, so redraws and scrolling work */
static unsigned short shadow[SCREEN_MAX_CELLS];

static unsigned int total(void)
{
    return cols * rows;
}

static void redraw_cell(unsigned int idx)
{
    unsigned short cell = shadow[idx];
    be->draw(idx % cols, idx / cols, (char)(cell & 0xFF), (cell >> 8) & 0x0F);
}

static void update_cursor(void)
{
    if (drawn != INVALID) {
        redraw_cell(drawn);
        drawn = INVALID;
    }
        be->cursor(cur_col, cur_row, cursor_visible && blink_phase);
    if (mode == OUTPUT_GRAPHICS && cursor_visible && blink_phase)
        drawn = cur_row * cols + cur_col;
}

static void scroll_up(void)
{
    unsigned int n = total();

    if (drawn != INVALID) {
        redraw_cell(drawn);
        drawn = INVALID;
    }

    if (mode == OUTPUT_GRAPHICS) {
        for (unsigned int i = 0; i + cols < n; i++)
            shadow[i] = shadow[i + cols];
        for (unsigned int i = n - cols; i < n; i++)
            shadow[i] = (unsigned short)(0x0F << 8 | ' ');
    }

    be->scroll();
    cur_row = rows - 1;
    scroll_count++;
}

/* ===== THE write function: every kernel write goes through here ===== */

/* Draw one cell and keep the graphics shadow copy in step */
static void put_cell(unsigned int col, unsigned int row, char c, unsigned char fg)
{
    unsigned int idx = row * cols + col;

    if (mode == OUTPUT_GRAPHICS) {
        unsigned short cell = (unsigned short)((fg & 0x0F) << 8 | (unsigned char)c);
        if (shadow[idx] == cell)
            return;
        shadow[idx] = cell;
    }
    be->draw(col, row, c, fg & 0x0F);
}

static void write_char(char c, unsigned char fg)
{
    if (c == '\n') {
        cur_col = 0;
        cur_row++;
        if (cur_row >= rows)
            scroll_up();
        return;
    }

    if (c == '\b') {
        /* Move back, erase, and stay there. Never advance. */
        if (cur_col > 0) {
            cur_col--;
        } else if (cur_row > 0) {
            cur_row--;
            cur_col = cols - 1;
        }
        put_cell(cur_col, cur_row, ' ', color);
        return;
    }

    put_cell(cur_col, cur_row, c, fg);

    cur_col++;
    if (cur_col >= cols) {
        cur_col = 0;
        cur_row++;
        if (cur_row >= rows)
            scroll_up();
    }
}

/* ---- Public API (same names as before) ---- */

void screen_init(void)
{
    struct display_info d;

    mode = output_current();
    if (mode == OUTPUT_GRAPHICS && display_get(&d)) {
        gfx_init(&d);
        cols = gfx_cols();
        rows = gfx_rows();
        if (cols * rows > SCREEN_MAX_CELLS)
            rows = SCREEN_MAX_CELLS / cols;
        be = &gfx_backend;
    } else {
        mode = OUTPUT_TEXT;
        cols = TEXT_COLS;
        rows = TEXT_ROWS;
        be = &text_backend;
    }

    cur_row = 0;
    cur_col = 0;
    drawn = INVALID;
}

enum output_mode screen_mode(void)
{
    return mode;
}

unsigned int screen_cols(void)
{
    return cols;
}

unsigned int screen_rows(void)
{
    return rows;
}

void screen_clear(void)
{
    if (mode == OUTPUT_GRAPHICS)
        for (unsigned int i = 0; i < total(); i++)
            shadow[i] = (unsigned short)(0x0F << 8 | ' ');

    be->clear();
    drawn = INVALID;
    cur_row = 0;
    cur_col = 0;
    update_cursor();
}

void screen_putchar(char c)
{
    write_char(c, color);
    update_cursor();
}

void screen_print(const char *s)
{
    while (*s)
        write_char(*s++, color);
    update_cursor();
}

void screen_cprint(const char *s, unsigned char fg)
{
    while (*s)
        write_char(*s++, fg & 0x0F);
    update_cursor();
}

void screen_eprint(const char *s)
{
    error_seen = 1;
    screen_cprint(s, VGA_COLOR_ERROR);
}

void screen_wprint(const char *s)
{
    error_seen = 1;
    screen_cprint(s, VGA_COLOR_WARN);
}

void screen_lprint(const char *s)
{
    error_seen = 1;
    screen_cprint(s, VGA_COLOR_USAGE);
}

void screen_print_u64(unsigned long long v)
{
    /* Shift-and-subtract division, so no 64-bit division helper is needed */
    char buf[21];
    int i = 0;

    if (v == 0)
        buf[i++] = '0';
    while (v > 0) {
        unsigned long long q = 0, r = 0;
        for (int b = 63; b >= 0; b--) {
            r = (r << 1) | ((v >> b) & 1);
            q <<= 1;
            if (r >= 10) {
                r -= 10;
                q |= 1;
            }
        }
        buf[i++] = (char)('0' + r);
        v = q;
    }
    while (i > 0)
        write_char(buf[--i], color);
    update_cursor();
}

void screen_set_color(unsigned char c)
{
    color = c & 0x0F;
}

unsigned char screen_get_color(void)
{
    return color;
}

void screen_put_at(unsigned int index, char c, unsigned char fg)
{
    if (index >= total())
        return;
    unsigned int col = index % cols;
    unsigned int row = index / cols;

    if (mode == OUTPUT_GRAPHICS) {
        unsigned short cell = (unsigned short)((fg & 0x0F) << 8 | (unsigned char)c);
        if (shadow[index] == cell)
            return;
        shadow[index] = cell;
    }
    be->draw(col, row, c, fg & 0x0F);
}

unsigned short screen_read_cell(unsigned int index)
{
    if (index >= total())
        return 0;
    return mode == OUTPUT_GRAPHICS ? shadow[index] : vga_read_cell(index);
}

void screen_write_cell(unsigned int index, unsigned short cell)
{
    screen_put_at(index, (char)(cell & 0xFF), (unsigned char)((cell >> 8) & 0x0F));
}

void screen_fill(unsigned int col, unsigned int row, unsigned int w, unsigned int h,
                 unsigned char fg)
{
    for (unsigned int j = 0; j < h; j++)
        for (unsigned int i = 0; i < w; i++)
            if (col + i < cols && row + j < rows)
                screen_put_at((row + j) * cols + col + i, (char)SOLID_BLOCK, fg);
}

void screen_put_right(int row, const char *s, unsigned char fg)
{
    if (row < 0 || row >= (int)rows)
        return;

    unsigned int len = 0;
    while (s[len])
        len++;
    if (len > cols)
        return;

    unsigned int start = cols - len;
    for (unsigned int i = 0; i < len; i++)
        screen_put_at((unsigned int)row * cols + start + i, s[i], fg);
}

void screen_get_cursor(unsigned int *row, unsigned int *col)
{
    *row = cur_row;
    *col = cur_col;
}

void screen_set_cursor_index(unsigned int index)
{
    if (index >= total())
        index = total() - 1;
    cur_row = index / cols;
    cur_col = index % cols;
    update_cursor();
}

void screen_show_cursor(int on)
{
    cursor_visible = on ? 1 : 0;
    update_cursor();
}

unsigned int screen_scroll_count(void)
{
    return scroll_count;
}

int screen_error_seen(void)
{
    return error_seen;
}

void screen_reset_error(void)
{
    error_seen = 0;
}

unsigned int screen_save(unsigned short *dst)
{
    for (unsigned int i = 0; i < total(); i++)
        dst[i] = screen_read_cell(i);
    return cur_row * cols + cur_col;
}

void screen_restore(const unsigned short *src, unsigned int cursor)
{
    for (unsigned int i = 0; i < total(); i++)
        screen_write_cell(i, src[i]);

    cur_row = cursor / cols;
    cur_col = cursor % cols;
    update_cursor();
}

/* Called by the timer about twice a second: toggles the cursor */
void screen_blink_tick(void)
{
    blink_phase = !blink_phase;
    update_cursor();
}

/* Called on every key or write: keeps the cursor solid while you type */
void screen_blink_reset(void)
{
    if (!blink_phase) {
        blink_phase = 1;
        update_cursor();
    }
}