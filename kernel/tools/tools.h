#ifndef TOOLS_H
#define TOOLS_H

#include "command.h"

/* Each tool's function. Add a prototype here for every new tool. */
void cmd_wc(int argc, char **argv);
void cmd_cp(int argc, char **argv);
void cmd_status(int argc, char **argv);
void cmd_tree(int argc, char **argv);
void cmd_find(int argc, char **argv);
void cmd_keymap(int argc, char **argv);
void cmd_sleep(int argc, char **argv);
void cmd_suspend(int argc, char **argv);
void cmd_hexdump(int argc, char **argv);
void cmd_mouse(int argc, char **argv);
void cmd_events(int argc, char **argv);
void cmd_clock(int argc, char **argv);
void cmd_display(int argc, char **argv);
void cmd_output(int argc, char **argv);
void cmd_screen(int argc, char **argv);

/* The registry the shell reads from */
extern const struct command tool_table[];
extern const unsigned int   tool_count;

#endif