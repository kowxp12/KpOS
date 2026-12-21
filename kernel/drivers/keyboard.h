#ifndef KEYBOARD_H
#define KEYBOARD_H

/* Special keys. Values are above 0xFF so they never clash with
   characters, including the CP437 letters used by German. */
#define KEY_UP     0x100
#define KEY_DOWN   0x101
#define KEY_LEFT   0x102
#define KEY_RIGHT  0x103
#define KEY_HOME   0x104
#define KEY_END    0x105
#define KEY_DEL    0x106
#define KEY_CAD    0x107   /* Ctrl+Alt+Delete */

void keyboard_handle(unsigned char scancode);

/* Switch layout: "us" or "de". Returns 0 on success, -1 if unknown. */
int keyboard_set_layout(const char *name);

/* Name of the current layout */
const char *keyboard_layout_name(void);

#endif