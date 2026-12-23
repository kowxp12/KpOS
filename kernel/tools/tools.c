#include "tools.h"

const struct command tool_table[] = {
    { "wc", "count lines, words, bytes: wc <name>", cmd_wc,                         0 },
    { "cp", "copy a file: cp <name> <new name>",    cmd_cp,                         0 },
    { "cp", "copy: cp <name> <new>, cp -r <folder> <new>", cmd_cp,                  0 },
    { "status", "show memory, disk, and uptime", cmd_status,                        0 },
    { "tree", "show folders and files as a tree", cmd_tree,                         0 },
    { "find", "search all files and folders: find <text>", cmd_find,                0 },
    { "keymap", "switch keyboard layout: keymap us | de", cmd_keymap,               0 },
    { "sleep", "black screen until Space, or sleep <1-60 s>", cmd_sleep,            0 },
    { "suspend", "black screen until Space; keeps your session", cmd_suspend,       0 },
    { "hexdump", "show a file in hex: hexdump <name>", cmd_hexdump,                 0 },
    { "mouse", "show mouse state, or: mouse watch", cmd_mouse,                      0 },
    { "events", "show recent keyboard and mouse events", cmd_events,                0 },
    { "clock", "show uptime with tenths: clock, or clock watch", cmd_clock,         0 },
    { "display", "show what GRUB reports about the screen", cmd_display,            0 },
    { "output", "show whether KpOS uses text or graphics", cmd_output,              0 },
    { "screen", "show display mode, or: screen test", cmd_screen,                   0 },
};

const unsigned int tool_count = sizeof(tool_table) / sizeof(tool_table[0]);