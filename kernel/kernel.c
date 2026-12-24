/*
KpOS Kernel v0.0.8
*/
#include "pit.h"
#include "screen.h"
#include "idt.h"
#include "pic.h"
#include "pmm.h"
#include "acpi.h"
#include "heap.h"
#include "shell.h"
#include "output.h"
#include "memmap.h"
#include "screen.h"
#include "ps2mouse.h"
#include "display_info.h"

void kernel_main(unsigned int magic, unsigned int mbi_addr)
{
    screen_clear();
    memmap_init(mbi_addr);
    display_init(mbi_addr);
    output_init(mbi_addr);
    screen_init();
    pmm_init(mbi_addr);
    pmm_selftest();

    heap_init();
    heap_selftest();

    if (magic != 0x36D76289) {
        screen_print("KpOS: Invalid boot magic.\n");
        for (;;)
            __asm__ volatile ("hlt");
    }

    idt_init();
    pic_init();
    pit_init();                 /* timer at TICKS_PER_SEC */
    ps2mouse_init();            /* optional: KpOS runs even with no mouse */
    acpi_init();
    __asm__ volatile ("sti");   /* turn interrupts on */

    screen_clear();

    shell_init();

    for (;;)
        __asm__ volatile ("hlt");
}
