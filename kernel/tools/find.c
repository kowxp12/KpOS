#include "tools.h"
#include "kpfs.h"
#include "screen.h"

void cmd_find(int argc, char **argv)
{
    if (argc < 2) {
        screen_lprint("Usage: find <text>\n");
        return;
    }
    kpfs_find(argv[1]);
}