#include "tools.h"
#include "screen.h"
#include "display_info.h"
#include "util.h"

#define C_TITLE 14      /* yellow */
#define C_LABEL 11      /* light cyan */
#define C_VALUE 10      /* light green */
#define C_TEXT  15      /* white */

/* Print an unsigned number in a color */
static void cnum(unsigned int v, unsigned char c)
{
    char buf[12];
    char out[12];
    int n = 0;
    int k = 0;

    do {
        buf[n++] = (char)('0' + v % 10);
        v /= 10;
    } while (v && n < 11);
    while (n > 0)
        out[k++] = buf[--n];
    out[k] = '\0';
    screen_cprint(out, c);
}

/* Report the active mode and size. Uses only the screen layer. */
static void show_info(void)
{
    struct display_info d;
    int have = display_get(&d);
    int graphics = screen_mode() == OUTPUT_GRAPHICS;

    screen_cprint("Mode: ", C_LABEL);
    screen_cprint(graphics ? "graphics\n" : "text\n", C_VALUE);

    screen_cprint("Cells: ", C_LABEL);
    cnum(screen_cols(), C_VALUE);
    screen_cprint(" x ", C_VALUE);
    cnum(screen_rows(), C_VALUE);
    screen_cprint("\n", C_TEXT);

    if (have && graphics) {
        screen_cprint("Pixels: ", C_LABEL);
        cnum(d.width, C_VALUE);
        screen_cprint(" x ", C_VALUE);
        cnum(d.height, C_VALUE);
        screen_cprint(", ", C_VALUE);
        cnum(d.bpp, C_VALUE);
        screen_cprint(" bits per pixel\n", C_VALUE);
    }
}

/* Color bars and the info, written only through the screen layer */
static void run_test(void)
{
    screen_clear();
    screen_set_cursor_index(0);
    screen_cprint("KpOS screen test\n", C_TITLE);

    for (unsigned int c = 0; c < 16; c++)
        screen_fill(c * 4, 2, 4, 2, c);

    screen_set_cursor_index(5 * screen_cols());
    show_info();
    screen_cprint("Bars show colors 0-15. Color 0 is black.\n", C_TEXT);
}

void cmd_screen(int argc, char **argv)
{
    if (argc >= 2 && str_eq(argv[1], "test")) {
        run_test();
        return;
    }
    show_info();
    screen_cprint("Try: screen test\n", C_LABEL);
}