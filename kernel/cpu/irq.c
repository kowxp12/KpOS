#include "screen.h"
#include "io.h"
#include "irq.h"
#include "keyboard.h"
#include "ps2mouse.h"

#define TIMER_IRQ      32   /* IRQ0 */
#define KEYBOARD_IRQ   33   /* IRQ1 */
#define MOUSE_IRQ      44   /* IRQ12, on the slave PIC */
#define DATA_PORT      0x60

static volatile unsigned int ticks = 0;

unsigned int irq_ticks(void)
{
    return ticks;
}

static unsigned int blink_div = 0;

void irq_handler(unsigned int irq)
{
    unsigned char data = 0;

    /* Keyboard and mouse both send their bytes through port 0x60 */
    if (irq == KEYBOARD_IRQ || irq == MOUSE_IRQ)
        data = inb(DATA_PORT);

    /* Acknowledge the PIC first, so a later interrupt can reach us
       while a command is waiting (sleep, suspend, mouse watch) */
    if (irq >= 40)
        outb(0xA0, 0x20);
    outb(0x20, 0x20);

    if (irq == TIMER_IRQ) {
        ticks++;
        if (++blink_div >= TICKS_PER_SEC / 2) {
            blink_div = 0;
            screen_blink_tick();
        }
    }
    else if (irq == KEYBOARD_IRQ)
        keyboard_handle(data);
    else if (irq == MOUSE_IRQ)
        ps2mouse_handle(data);
}