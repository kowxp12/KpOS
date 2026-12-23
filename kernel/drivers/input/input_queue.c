#include "input_queue.h"
#include "irq.h"

#define QUEUE_SIZE   64
#define HISTORY_SIZE 8

static struct event queue[QUEUE_SIZE];
static volatile unsigned int q_head = 0;      /* next slot to write */
static volatile unsigned int q_tail = 0;      /* next slot to read */
static volatile unsigned int q_dropped = 0;

static struct event history[HISTORY_SIZE];
static unsigned int h_total = 0;              /* events ever pushed */

/* Turn interrupts off, returning the previous flags */
static unsigned int irq_save(void)
{
    unsigned int flags;
    __asm__ volatile ("pushf; pop %0; cli" : "=r"(flags));
    return flags;
}

static void irq_restore(unsigned int flags)
{
    __asm__ volatile ("push %0; popf" : : "r"(flags) : "memory", "cc");
}

void events_push(unsigned char type, unsigned int code, int x, int y)
{
    struct event e;
    e.type = type;
    e.code = code;
    e.x = x;
    e.y = y;
    e.tick = irq_ticks();

    history[h_total % HISTORY_SIZE] = e;
    h_total++;

    unsigned int next = (q_head + 1) % QUEUE_SIZE;
    if (next == q_tail) {
        q_dropped++;            /* full: the newest event is dropped */
        return;
    }
    queue[q_head] = e;
    q_head = next;
}

int events_pop(struct event *out)
{
    unsigned int flags = irq_save();

    if (q_tail == q_head) {
        irq_restore(flags);
        return 0;
    }

    *out = queue[q_tail];
    q_tail = (q_tail + 1) % QUEUE_SIZE;
    irq_restore(flags);
    return 1;
}

unsigned int events_queued(void)
{
    return (q_head + QUEUE_SIZE - q_tail) % QUEUE_SIZE;
}

unsigned int events_dropped(void)
{
    return q_dropped;
}

unsigned int events_recent(struct event *out, unsigned int max)
{
    unsigned int n = h_total < HISTORY_SIZE ? h_total : HISTORY_SIZE;
    if (n > max)
        n = max;

    unsigned int start = h_total - n;
    for (unsigned int i = 0; i < n; i++)
        out[i] = history[(start + i) % HISTORY_SIZE];
    return n;
}