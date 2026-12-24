#include "tools.h"
#include "kpfs.h"
#include "screen.h"
#include "util.h"

#define TOOL_BUF 2048

static char buf[TOOL_BUF];

void cmd_wc(int argc, char **argv)
{
    if (argc < 2) {
        screen_lprint("Usage: wc <name>\n");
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

    unsigned int lines = 0;
    unsigned int words = 0;
    int in_word = 0;

    for (unsigned int i = 0; i < len; i++) {
        char c = buf[i];

        if (c == '\n')
            lines++;

        if (c == ' ' || c == '\n' || c == '\t') {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            words++;
        }
    }

    print_udec(lines);
    screen_print(" lines, ");
    print_udec(words);
    screen_print(" words, ");
    print_udec(len);
    screen_print(" bytes\n");
}