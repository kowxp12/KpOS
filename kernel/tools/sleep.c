#include "tools.h"
#include "shell.h"
#include "util.h"
#include "vga.h"
#include "irq.h"

#define SLEEP_MAX 60

void cmd_sleep(int argc, char **argv)
{
    /* sleep alone: until Space */
    if (argc < 2) {
        shell_wait(' ', 0, "Sleeping");
        vga_print("Awake.\n");
        return;
    }

    /* sleep <n>: for n seconds, or until Space */
    unsigned int secs;
    if (!parse_uint(argv[1], &secs) || secs == 0 || secs > SLEEP_MAX) {
        vga_lprint("Usage: sleep, or sleep <1-60 seconds>\n");
        return;
    }

    shell_wait(' ', secs * TICKS_PER_SEC, "Sleeping");
    vga_print("Awake.\n");
}