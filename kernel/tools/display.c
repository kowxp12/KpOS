#include "tools.h"
#include "display_info.h"
#include "util.h"
#include "screen.h"

static void put_hex32(unsigned int v)
{
    const char *digits = "0123456789ABCDEF";
    screen_print("0x");
    for (int shift = 28; shift >= 0; shift -= 4)
        screen_putchar(digits[(v >> shift) & 0xF]);
}

void cmd_display(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    struct display_info d;
    if (!display_get(&d)) {
        screen_wprint("Display: GRUB sent no framebuffer details\n");
        return;
    }

    screen_print("Display: ");
    if (d.type == DISPLAY_TEXT) {
        screen_print("text mode, ");
        print_udec(d.width);
        screen_print(" x ");
        print_udec(d.height);
        screen_print(" characters\n");
    } else {
        print_udec(d.width);
        screen_print(" x ");
        print_udec(d.height);
        screen_print(" pixels, ");
        print_udec(d.bpp);
        screen_print(" bits per pixel");
        screen_print(d.type == DISPLAY_RGB ? ", RGB\n" : ", indexed colors\n");
    }

    screen_print("Screen memory: ");
    put_hex32((unsigned int)d.addr);
    screen_print("  pitch ");
    print_udec(d.pitch);
    screen_putchar('\n');
}