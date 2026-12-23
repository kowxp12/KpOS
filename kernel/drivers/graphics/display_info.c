#include "display_info.h"

#define TAG_END         0
#define TAG_FRAMEBUFFER 8

static struct display_info info;

/* Layout of the framebuffer tag, as defined by Multiboot2 */
struct fb_tag {
    unsigned int       type;
    unsigned int       size;
    unsigned long long addr;
    unsigned int       pitch;
    unsigned int       width;
    unsigned int       height;
    unsigned char      bpp;
    unsigned char      fb_type;
    unsigned char      reserved;
} __attribute__((packed));

void display_init(unsigned int mbi_addr)
{
    const unsigned char *block = (const unsigned char *)mbi_addr;
    unsigned int total = *(const unsigned int *)block;
    const unsigned char *p = block + 8;
    const unsigned char *end = block + total;

    info.present = 0;

    while (p < end) {
        const unsigned int *tag = (const unsigned int *)p;

        if (tag[0] == TAG_END)
            break;

        if (tag[0] == TAG_FRAMEBUFFER) {
            const struct fb_tag *f = (const struct fb_tag *)p;

            info.present = 1;
            info.addr    = f->addr;
            info.pitch   = f->pitch;
            info.width   = f->width;
            info.height  = f->height;
            info.bpp     = f->bpp;
            info.type    = f->fb_type;
        }

        /* Tags are padded to a multiple of 8 bytes */
        p += (tag[1] + 7) & ~7u;
    }
}

int display_get(struct display_info *out)
{
    *out = info;
    return info.present;
}