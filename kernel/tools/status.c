#include "tools.h"
#include "vga.h"
#include "util.h"
#include "pmm.h"
#include "heap.h"
#include "irq.h"
#include "block.h"
#include "kpfs.h"

/* Print a label in the accent color, then a colon */
static void label(const char *text)
{
    vga_cprint(text, 14);
    vga_print(": ");
}

void cmd_status(int argc, char **argv)
{
    label("Ticks");
    print_udec(irq_ticks());
    vga_putchar('\n');

    (void)argc;
    (void)argv;

    /* Uptime: the timer runs about 18 times per second */
    unsigned int secs = irq_ticks() / 18;
    label("Uptime");
    print_udec(secs / 60);
    vga_print("m ");
    print_udec(secs % 60);
    vga_print("s\n");

    /* Memory: 4 KB pages, so 256 pages make one MB */
    unsigned int pages = pmm_free_pages();
    label("Memory");
    print_udec(pages / 256);
    vga_print(" MB free (");
    print_udec(pages);
    vga_print(" pages)\n");

    label("Heap");
    print_udec(heap_free_bytes());
    vga_print(" bytes free\n");

    label("Disk");
    if (block_init() != 0) {
        vga_wprint("not found\n");
        return;
    }
    vga_print_u64(block_sectors());
    vga_print(" sectors, ");
    vga_print(kpfs_probe() ? "KPFS v2\n" : "not formatted\n");
}