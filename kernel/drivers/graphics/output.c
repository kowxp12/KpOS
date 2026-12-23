#include "output.h"
#include "display_info.h"

static enum output_mode mode = OUTPUT_TEXT;

/* Paint the whole framebuffer dark green. This proves the framebuffer
   address and size are correct. */
static void paint_test(const struct display_info *d)
{
    volatile unsigned int *fb = (volatile unsigned int *)(unsigned int)d->addr;
    unsigned int per_row = d->pitch / 4;

    for (unsigned int y = 0; y < d->height; y++)
        for (unsigned int x = 0; x < d->width; x++)
            fb[y * per_row + x] = 0x00103020;
}

void output_init(unsigned int mbi_addr)
{
    struct display_info d;

    (void)mbi_addr;
    mode = OUTPUT_TEXT;

    /* Use graphics only if GRUB gave us a usable 32-bit RGB framebuffer.
       The text build never gets one, so it stays in text mode. */
    if (!display_get(&d))
        return;
    if (d.type != DISPLAY_RGB || d.bpp != 32)
        return;
    if (d.addr >> 32)
        return;

    paint_test(&d);
    mode = OUTPUT_GRAPHICS;
}

enum output_mode output_current(void)
{
    return mode;
}