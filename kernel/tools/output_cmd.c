#include "tools.h"
#include "display_info.h"
#include "output.h"
#include "util.h"
#include "vga.h"

void cmd_output(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    struct display_info d;
    int have = display_get(&d);

    vga_print("Output in use: ");
    vga_print(output_current() == OUTPUT_GRAPHICS ? "graphics\n" : "text\n");

    if (!have) {
        vga_wprint("GRUB sent no display details.\n");
        return;
    }

    if (d.type == DISPLAY_TEXT) {
        vga_print("GRUB mode: text, ");
        print_udec(d.width);
        vga_print(" x ");
        print_udec(d.height);
        vga_print(" characters\n");
        vga_print("For graphics, reboot and choose \"KpOS (graphics)\".\n");
    } else {
        vga_print("GRUB mode: ");
        print_udec(d.width);
        vga_print(" x ");
        print_udec(d.height);
        vga_print(", ");
        print_udec(d.bpp);
        vga_print(" bits per pixel\n");
    }
}