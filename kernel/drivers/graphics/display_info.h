#ifndef DISPLAY_INFO_H
#define DISPLAY_INFO_H

/* Framebuffer type values from the Multiboot2 spec */
#define DISPLAY_INDEXED  0
#define DISPLAY_RGB      1
#define DISPLAY_TEXT     2

struct display_info {
    int                 present;    /* 1 if GRUB sent a framebuffer tag */
    unsigned char       type;       /* DISPLAY_INDEXED, DISPLAY_RGB, DISPLAY_TEXT */
    unsigned long long  addr;       /* memory address of the screen */
    unsigned int        pitch;      /* bytes per row (pixels: per line) */
    unsigned int        width;      /* pixels, or characters in text mode */
    unsigned int        height;
    unsigned char       bpp;        /* bits per pixel (or per cell in text mode) */
};

/* Read the framebuffer tag from the Multiboot2 info block */
void display_init(unsigned int mbi_addr);

/* Copy the display details. Returns 1 if they were found. */
int display_get(struct display_info *out);

#endif