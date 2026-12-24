#ifndef SCREEN_H
#define SCREEN_H

#include "vga.h"
#include "output.h"

/* The most character cells we track (columns x rows) */
#define SCREEN_MAX_CELLS 8192

void screen_init(void);
enum output_mode screen_mode(void);
unsigned int screen_cols(void);
unsigned int screen_rows(void);

void screen_clear(void);
void screen_putchar(char c);
void screen_print(const char *s);
void screen_cprint(const char *s, unsigned char color);
void screen_eprint(const char *s);
void screen_wprint(const char *s);
void screen_lprint(const char *s);
void screen_print_u64(unsigned long long v);
void screen_set_color(unsigned char color);
unsigned char screen_get_color(void);

void screen_put_at(unsigned int index, char c, unsigned char color);
unsigned short screen_read_cell(unsigned int index);
void screen_write_cell(unsigned int index, unsigned short cell);
void screen_fill(unsigned int col, unsigned int row, unsigned int w, unsigned int h,
                 unsigned char color);
void screen_put_right(int row, const char *s, unsigned char color);

void screen_get_cursor(unsigned int *row, unsigned int *col);
void screen_set_cursor_index(unsigned int index);
void screen_show_cursor(int on);

unsigned int screen_scroll_count(void);
int  screen_error_seen(void);
void screen_reset_error(void);

unsigned int screen_save(unsigned short *dst);
void screen_restore(const unsigned short *src, unsigned int cursor);

void screen_blink_tick(void);
void screen_blink_reset(void);

#endif