#include "tools.h"
#include "display_info.h"
#include "util.h"
#include "vga.h"

static void put_hex32(unsigned int v)
{
    const char *digits = "0123456789ABCDEF";
    vga_print("0x");
    for (int shift = 28; shift >= 0; shift -= 4)
        vga_putchar(digits[(v >> shift) & 0xF]);
}

void cmd_display(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    struct display_info d;
    if (!display_get(&d)) {
        vga_wprint("Display: GRUB sent no framebuffer details\n");
        return;
    }

    vga_print("Display: ");
    if (d.type == DISPLAY_TEXT) {
        vga_print("text mode, ");
        print_udec(d.width);
        vga_print(" x ");
        print_udec(d.height);
        vga_print(" characters\n");
    } else {
        print_udec(d.width);
        vga_print(" x ");
        print_udec(d.height);
        vga_print(" pixels, ");
        print_udec(d.bpp);
        vga_print(" bits per pixel");
        vga_print(d.type == DISPLAY_RGB ? ", RGB\n" : ", indexed colors\n");
    }

    vga_print("Screen memory: ");
    put_hex32((unsigned int)d.addr);
    vga_print("  pitch ");
    print_udec(d.pitch);
    vga_putchar('\n');
}