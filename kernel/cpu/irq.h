#ifndef IRQ_H
#define IRQ_H

/* Timer interrupts per second. The PIT is set to this rate at boot. */
#define TICKS_PER_SEC 100

unsigned int irq_ticks(void);

#endif