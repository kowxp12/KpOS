#ifndef GFX_H
#define GFX_H

#include "display_info.h"

/* Graphics backend. Colors are the 16 VGA palette indexes (0-15).
   Positions are character cells, 8 x 16 pixels each. */
void gfx_init(const struct display_info *d);
unsigned int gfx_cols(void);
unsigned int gfx_rows(void);
unsigned int gfx_rgb(unsigned int index);
void gfx_clear(unsigned int index);
void gfx_fill(unsigned int col, unsigned int row, unsigned int w, unsigned int h,
              unsigned int index);
void gfx_cell(unsigned int col, unsigned int row, char c, unsigned int index);
void gfx_scroll_up(unsigned int n, unsigned int index);
void gfx_underline(unsigned int col, unsigned int row, unsigned int index);

#endif