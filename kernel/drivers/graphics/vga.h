#include <stdint.h>

#ifndef VGA_H
#define VGA_H

#define VGA_COLOR_ERROR  0x0C /* light red */
#define VGA_COLOR_WARN   0x0E /* yellow */
#define VGA_COLOR_USAGE  0x0B /* light cyan */
#define VGA_COLOR_OK     0x0A /* light green */

void vga_clear(void);
void vga_putchar(char c);
void vga_print(const char *s);
void vga_set_color(unsigned char color);

void vga_cprint(const char *s, unsigned char color);
void vga_eprint(const char *s);
void vga_wprint(const char *s);
void vga_lprint(const char *s);

void vga_reset_error(void);
void vga_get_cursor(unsigned int *row, unsigned int *col);
void vga_put_right(int row, const char *s, unsigned char color);

void vga_put_at(unsigned int index, char c, unsigned char color);
void vga_set_cursor_index(unsigned int index);

void vga_print_u64(uint64_t v);

unsigned int vga_scroll_count(void);

int vga_error_seen(void);

/* Turn the display off or on. Screen memory is not changed. */
void vga_screen_off(void);
void vga_screen_on(void);

/* Save and restore the whole screen, including the cursor position */
unsigned int vga_save_screen(unsigned short *dst);
void vga_restore_screen(const unsigned short *src, unsigned int cursor);

/* Show or hide the blinking cursor */
void vga_show_cursor(int on);

/* Read or write one raw screen cell (character in the low byte, color in the high byte) */
unsigned short vga_read_cell(unsigned int index);
void vga_write_cell(unsigned int index, unsigned short cell);

#endif