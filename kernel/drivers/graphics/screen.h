#ifndef SCREEN_H
#define SCREEN_H

#include "output.h"

/* One drawing interface for both modes. Colors are the 16 VGA colors (0-15).
   Positions are character cells: 80 x 25 in text mode, and about 100 x 37
   in graphics mode at 800 x 600. */

void screen_init(void);                  /* call after output_init() */
enum output_mode screen_mode(void);
unsigned int screen_cols(void);
unsigned int screen_rows(void);

void screen_clear(void);
void screen_set_cursor(unsigned int col, unsigned int row);
void screen_print(const char *s, unsigned int color);
void screen_print_udec(unsigned int value, unsigned int color);
void screen_fill(unsigned int col, unsigned int row, unsigned int w, unsigned int h,
                 unsigned int color);

#endif