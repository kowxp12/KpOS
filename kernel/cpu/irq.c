#include "vga.h"
#include "io.h"
#include "irq.h"
#include "keyboard.h"

#define TIMER_IRQ      32   /* IRQ0 (32 + 0) */
#define KEYBOARD_IRQ   33   /* IRQ1 (32 + 1) */
#define KEYBOARD_PORT  0x60

static volatile unsigned int ticks = 0;

unsigned int irq_ticks(void)
{
    return ticks;
}

void irq_handler(unsigned int irq)
{
    unsigned char scancode = 0;

    if (irq == KEYBOARD_IRQ)
        scancode = inb(KEYBOARD_PORT);

    /* Acknowledge the PIC first, so a later key press can interrupt a
       command that is waiting (such as sleep or suspend). */
    if (irq >= 40)
        outb(0xA0, 0x20);
    outb(0x20, 0x20);

    if (irq == TIMER_IRQ)
        ticks++;
    else if (irq == KEYBOARD_IRQ)
        keyboard_handle(scancode);
}