#include "tools.h"
#include "irq.h"
#include "shell.h"
#include "util.h"
#include "screen.h"

static void put_fixed(unsigned int ticks)
{
    /* Seconds with one decimal place, e.g. 12.3 */
    print_udec(ticks / TICKS_PER_SEC);
    screen_putchar('.');
    print_udec((ticks % TICKS_PER_SEC) * 10 / TICKS_PER_SEC);
}

static void draw_clock(void)
{
    unsigned int t = irq_ticks();
    unsigned int c = 0;

    /* Draw in the top-left corner, in yellow */
    const char *label = "Uptime ";
    while (*label)
        screen_put_at(c++, *label++, 0x0E);

    unsigned int ticks = t;
    unsigned int secs = ticks / TICKS_PER_SEC;
    unsigned int frac = (ticks % TICKS_PER_SEC) * 10 / TICKS_PER_SEC;

    char buf[16];
    int n = 0;
    buf[n++] = (char)('0' + frac);
    buf[n++] = '.';
    do {
        buf[n++] = (char)('0' + secs % 10);
        secs /= 10;
    } while (secs && n < 15);
    while (n > 0)
        screen_put_at(c++, buf[--n], 0x0E);
    screen_put_at(c++, 's', 0x0E);
    while (c < 24)
        screen_put_at(c++, ' ', 0x0E);
}

void cmd_clock(int argc, char **argv)
{
    if (argc >= 2 && str_eq(argv[1], "watch")) {
        screen_print("Live clock for 10 seconds. Space ends early.\n");
        shell_watch(' ', 10 * TICKS_PER_SEC, draw_clock);
        screen_print("Clock stopped.\n");
        return;
    }

    screen_print("Ticks since boot: ");
    print_udec(irq_ticks());
    screen_print("  (");
    print_udec(TICKS_PER_SEC);
    screen_print(" per second)\n");

    screen_print("Uptime: ");
    put_fixed(irq_ticks());
    screen_print(" seconds\n");
    screen_print("Try: clock watch\n");
}