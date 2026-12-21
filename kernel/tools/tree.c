#include "tools.h"
#include "kpfs.h"

void cmd_tree(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    kpfs_tree();
}