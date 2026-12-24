#include "tools.h"
#include "screen.h"
#include "util.h"
#include "pmm.h"
#include "heap.h"
#include "irq.h"
#include "block.h"
#include "kpfs.h"

/* Print a label in the accent color, then a colon */
static void label(const char *text)
{
    screen_cprint(text, 14);
    screen_print(": ");
}

void cmd_status(int argc, char **argv)
{
    label("Ticks");
    print_udec(irq_ticks());
    screen_putchar('\n');

    (void)argc;
    (void)argv;

    unsigned int secs = irq_ticks() / TICKS_PER_SEC;
    label("Uptime");
    print_udec(secs / 60);
    screen_print("m ");
    print_udec(secs % 60);
    screen_print("s\n");

    /* Memory: 4 KB pages, so 256 pages make one MB */
    unsigned int pages = pmm_free_pages();
    label("Memory");
    print_udec(pages / 256);
    screen_print(" MB free (");
    print_udec(pages);
    screen_print(" pages)\n");

    label("Heap");
    print_udec(heap_free_bytes());
    screen_print(" bytes free\n");

    label("Disk");
    if (block_init() != 0) {
        screen_wprint("not found\n");
        return;
    }
    screen_print_u64(block_sectors());
    screen_print(" sectors, ");
    screen_print(kpfs_probe() ? "KPFS v2\n" : "not formatted\n");
}