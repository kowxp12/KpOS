#include "tools.h"
#include "display_info.h"
#include "output.h"
#include "util.h"
#include "screen.h"

void cmd_output(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    struct display_info d;
    int have = display_get(&d);

    screen_print("Output in use: ");
    screen_print(output_current() == OUTPUT_GRAPHICS ? "graphics\n" : "text\n");

    if (!have) {
        screen_wprint("GRUB sent no display details.\n");
        return;
    }

    if (d.type == DISPLAY_TEXT) {
        screen_print("GRUB mode: text, ");
        print_udec(d.width);
        screen_print(" x ");
        print_udec(d.height);
        screen_print(" characters\n");
        screen_print("For graphics, reboot and choose \"KpOS (graphics)\".\n");
    } else {
        screen_print("GRUB mode: ");
        print_udec(d.width);
        screen_print(" x ");
        print_udec(d.height);
        screen_print(", ");
        print_udec(d.bpp);
        screen_print(" bits per pixel\n");
    }
}