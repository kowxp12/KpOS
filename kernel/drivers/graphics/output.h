#ifndef OUTPUT_H
#define OUTPUT_H

enum output_mode {
    OUTPUT_TEXT = 0,
    OUTPUT_GRAPHICS = 1,
};

/* Choose the output from the menu entry's word ("graphics" or "text") and
   the framebuffer GRUB set up. Pass the Multiboot2 info address. */
void output_init(unsigned int mbi_addr);

/* The output KpOS is using right now */
enum output_mode output_current(void);

#endif