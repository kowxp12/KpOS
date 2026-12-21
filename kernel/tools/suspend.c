#include "tools.h"
#include "shell.h"
#include "vga.h"

void cmd_suspend(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    shell_wait(' ', 0, "Suspended");
    vga_print("Resumed. History and the current line are unchanged.\n");
}