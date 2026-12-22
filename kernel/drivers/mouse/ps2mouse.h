#ifndef PS2MOUSE_H
#define PS2MOUSE_H

struct mouse_state {
    int           x;          /* column, 0-79 (text mode) */
    int           y;          /* row, 0-24 */
    unsigned char buttons;    /* bit 0 = left, bit 1 = right, bit 2 = middle */
    unsigned int  packets;    /* packets received since boot */
    int           present;    /* 1 if the mouse was found and enabled */
};

/* Find and enable the PS/2 mouse. Returns 0 on success, -1 if none. */
int ps2mouse_init(void);

/* Called by the IRQ12 handler with each byte from the mouse */
void ps2mouse_handle(unsigned char byte);

/* Copy the current state. Returns 1 if a mouse is present. */
int ps2mouse_get(struct mouse_state *out);

#endif