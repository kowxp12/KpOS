#include "tools.h"
#include "kpfs.h"
#include "screen.h"

#define TOOL_BUF 2048

static char buf[TOOL_BUF];

static void put_hex_byte(unsigned char b)
{
    const char *digits = "0123456789ABCDEF";
    screen_putchar(digits[b >> 4]);
    screen_putchar(digits[b & 0x0F]);
}

/* Offsets fit in 4 hex digits, since files are at most 2048 bytes */
static void put_offset(unsigned int off)
{
    const char *digits = "0123456789ABCDEF";
    for (int shift = 12; shift >= 0; shift -= 4)
        screen_putchar(digits[(off >> shift) & 0xF]);
}

void cmd_hexdump(int argc, char **argv)
{
    if (argc < 2) {
        screen_lprint("Usage: hexdump <name>\n");
        return;
    }

    unsigned int len = 0;
    int r = kpfs_load(argv[1], buf, TOOL_BUF, &len);
    if (r == 1) {
        screen_wprint("No file named ");
        screen_wprint(argv[1]);
        screen_putchar('\n');
        return;
    }
    if (r != 0)
        return;

    if (len == 0) {
        screen_print("(empty file)\n");
        return;
    }

    /* 16 bytes per row: offset, hex bytes, then the text column */
    for (unsigned int row = 0; row < len; row += 16) {
        put_offset(row);
        screen_print("  ");

        for (unsigned int i = 0; i < 16; i++) {
            if (row + i < len)
                put_hex_byte((unsigned char)buf[row + i]);
            else
                screen_print("  ");
            screen_putchar(' ');
        }

        screen_print(" |");
        for (unsigned int i = 0; i < 16 && row + i < len; i++) {
            unsigned char c = (unsigned char)buf[row + i];
            screen_putchar((c >= 0x20 && c <= 0x7E) ? (char)c : '.');
        }
        screen_print("|\n");
    }
}