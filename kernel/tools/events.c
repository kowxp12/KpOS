#include "tools.h"
#include "input_queue.h"
#include "screen.h"
#include "util.h"

#define SHOW 8

static void put_type(unsigned char t)
{
    if (t == EV_KEY)
        screen_print("key     ");
    else if (t == EV_MOUSE_MOVE)
        screen_print("move    ");
    else if (t == EV_MOUSE_BUTTON)
        screen_print("button  ");
    else
        screen_print("?       ");
}

static void put_detail(const struct event *e)
{
    const char *hex = "0123456789ABCDEF";

    if (e->type == EV_KEY) {
        unsigned int k = e->code;
        if (k >= 0x20 && k <= 0x7E) {
            screen_print("'");
            screen_putchar((char)k);
            screen_print("'");
        } else {
            screen_print("code 0x");
            screen_putchar(hex[(k >> 8) & 0xF]);
            screen_putchar(hex[(k >> 4) & 0xF]);
            screen_putchar(hex[k & 0xF]);
        }
    } else if (e->type == EV_MOUSE_MOVE) {
        screen_print("col ");
        print_udec((unsigned int)e->x);
        screen_print(", row ");
        print_udec((unsigned int)e->y);
    } else if (e->type == EV_MOUSE_BUTTON) {
        screen_print("buttons ");
        screen_putchar((e->code & 1) ? 'L' : '-');
        screen_putchar((e->code & 2) ? 'R' : '-');
        screen_putchar((e->code & 4) ? 'M' : '-');
    }
}

void cmd_events(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    screen_print("Queued: ");
    print_udec(events_queued());
    screen_print("   Dropped: ");
    print_udec(events_dropped());
    screen_putchar('\n');

    struct event recent[SHOW];
    unsigned int n = events_recent(recent, SHOW);

    if (n == 0) {
        screen_print("No events yet. Press a key or move the mouse.\n");
        return;
    }

    screen_print("Last ");
    print_udec(n);
    screen_print(" events (tick, type, detail):\n");

    for (unsigned int i = 0; i < n; i++) {
        screen_print("  ");
        print_udec(recent[i].tick);
        screen_print("  ");
        put_type(recent[i].type);
        screen_print("  ");
        put_detail(&recent[i]);
        screen_putchar('\n');
    }
}