#include "tools.h"
#include "input_queue.h"
#include "vga.h"
#include "util.h"

#define SHOW 8

static void put_type(unsigned char t)
{
    if (t == EV_KEY)
        vga_print("key     ");
    else if (t == EV_MOUSE_MOVE)
        vga_print("move    ");
    else if (t == EV_MOUSE_BUTTON)
        vga_print("button  ");
    else
        vga_print("?       ");
}

static void put_detail(const struct event *e)
{
    const char *hex = "0123456789ABCDEF";

    if (e->type == EV_KEY) {
        unsigned int k = e->code;
        if (k >= 0x20 && k <= 0x7E) {
            vga_print("'");
            vga_putchar((char)k);
            vga_print("'");
        } else {
            vga_print("code 0x");
            vga_putchar(hex[(k >> 8) & 0xF]);
            vga_putchar(hex[(k >> 4) & 0xF]);
            vga_putchar(hex[k & 0xF]);
        }
    } else if (e->type == EV_MOUSE_MOVE) {
        vga_print("col ");
        print_udec((unsigned int)e->x);
        vga_print(", row ");
        print_udec((unsigned int)e->y);
    } else if (e->type == EV_MOUSE_BUTTON) {
        vga_print("buttons ");
        vga_putchar((e->code & 1) ? 'L' : '-');
        vga_putchar((e->code & 2) ? 'R' : '-');
        vga_putchar((e->code & 4) ? 'M' : '-');
    }
}

void cmd_events(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    vga_print("Queued: ");
    print_udec(events_queued());
    vga_print("   Dropped: ");
    print_udec(events_dropped());
    vga_putchar('\n');

    struct event recent[SHOW];
    unsigned int n = events_recent(recent, SHOW);

    if (n == 0) {
        vga_print("No events yet. Press a key or move the mouse.\n");
        return;
    }

    vga_print("Last ");
    print_udec(n);
    vga_print(" events (tick, type, detail):\n");

    for (unsigned int i = 0; i < n; i++) {
        vga_print("  ");
        print_udec(recent[i].tick);
        vga_print("  ");
        put_type(recent[i].type);
        vga_print("  ");
        put_detail(&recent[i]);
        vga_putchar('\n');
    }
}