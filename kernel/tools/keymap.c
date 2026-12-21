#include "tools.h"
#include "keyboard.h"
#include "vga.h"

void cmd_keymap(int argc, char **argv)
{
    if (argc < 2) {
        vga_print("Keyboard layout: ");
        vga_print(keyboard_layout_name());
        vga_print("\nAvailable: us, de.  Usage: keymap <name>\n");
        return;
    }

    if (keyboard_set_layout(argv[1]) != 0) {
        vga_wprint("Unknown layout: ");
        vga_wprint(argv[1]);
        vga_putchar('\n');
        return;
    }

    vga_print("Keyboard layout set to ");
    vga_print(keyboard_layout_name());
    vga_putchar('\n');
}