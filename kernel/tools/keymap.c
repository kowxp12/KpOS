#include "tools.h"
#include "keyboard.h"
#include "screen.h"

void cmd_keymap(int argc, char **argv)
{
    if (argc < 2) {
        screen_print("Keyboard layout: ");
        screen_print(keyboard_layout_name());
        screen_print("\nAvailable: us, de.  Usage: keymap <name>\n");
        return;
    }

    if (keyboard_set_layout(argv[1]) != 0) {
        screen_wprint("Unknown layout: ");
        screen_wprint(argv[1]);
        screen_putchar('\n');
        return;
    }

    screen_print("Keyboard layout set to ");
    screen_print(keyboard_layout_name());
    screen_putchar('\n');
}