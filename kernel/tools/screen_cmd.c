#include "tools.h"
#include "screen.h"
#include "display_info.h"
#include "util.h"

#define C_TITLE 14      /* yellow */
#define C_LABEL 11      /* light cyan */
#define C_VALUE 10      /* light green */
#define C_TEXT  15      /* white */

/* Describes the active mode. Uses only the screen layer, so it works in both modes. */
static void show_info(void)
{
    struct display_info d;
    int have = display_get(&d);

    screen_print("Mode: ", C_LABEL);
    screen_print(screen_mode() == OUTPUT_GRAPHICS ? "graphics" : "text", C_VALUE);

    screen_print("\nCells: ", C_LABEL);
    screen_print_udec(screen_cols(), C_VALUE);
    screen_print(" x ", C_VALUE);
    screen_print_udec(screen_rows(), C_VALUE);

    if (have && screen_mode() == OUTPUT_GRAPHICS) {
        screen_print("\nPixels: ", C_LABEL);
        screen_print_udec(d.width, C_VALUE);
        screen_print(" x ", C_VALUE);
        screen_print_udec(d.height, C_VALUE);
        screen_print(", ", C_VALUE);
        screen_print_udec(d.bpp, C_VALUE);
        screen_print(" bits per pixel", C_VALUE);
    }
    screen_print("\n", C_TEXT);
}

/* Draws the 16 palette colors as bars, then the info, in whichever mode is active */
static void run_test(void)
{
    screen_clear();
    screen_set_cursor(0, 0);
    screen_print("KpOS screen test\n", C_TITLE);

    for (unsigned int c = 0; c < 16; c++)
        screen_fill(c * 4, 2, 4, 2, c);

    screen_set_cursor(0, 5);
    show_info();
    screen_print("\nBars show colors 0 to 15. Color 0 is black.\n", C_TEXT);
    screen_print("Text in graphics mode shows as blocks until the font step.\n", C_LABEL);
}

void cmd_screen(int argc, char **argv)
{
    if (argc >= 2 && str_eq(argv[1], "test")) {
        run_test();
        return;
    }
    show_info();
    screen_print("Graphics text uses the built-in 8x16 font.\n", C_LABEL);
}