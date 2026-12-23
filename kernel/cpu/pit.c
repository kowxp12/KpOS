#include "pit.h"
#include "io.h"
#include "irq.h"

#define PIT_CHANNEL0  0x40
#define PIT_COMMAND   0x43
#define PIT_INPUT_HZ  1193182u   /* the chip's fixed input clock */

void pit_init(void)
{
    unsigned int divisor = PIT_INPUT_HZ / TICKS_PER_SEC;

    /* Channel 0, low byte then high byte, mode 3 (square wave) */
    outb(PIT_COMMAND, 0x36);
    outb(PIT_CHANNEL0, divisor & 0xFF);
    outb(PIT_CHANNEL0, (divisor >> 8) & 0xFF);
}