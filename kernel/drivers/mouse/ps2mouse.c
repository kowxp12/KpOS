#include "ps2mouse.h"
#include "io.h"
#include "input_queue.h"

#define DATA_PORT     0x60
#define STATUS_PORT   0x64      /* read: status, write: controller command */
#define ST_OUT_FULL   0x01
#define ST_IN_FULL    0x02
#define TIMEOUT       100000

#define SCREEN_COLS   80
#define SCREEN_ROWS   25

static struct mouse_state st;
static unsigned char packet[3];
static unsigned int  phase = 0;
static int fx = 0, fy = 0;      /* sub-cell movement, in mouse counts */
static unsigned char last_buttons = 0;

static int wait_input_clear(void)
{
    for (unsigned int t = 0; t < TIMEOUT; t++)
        if (!(inb(STATUS_PORT) & ST_IN_FULL))
            return 0;
    return -1;
}

static int wait_output_full(void)
{
    for (unsigned int t = 0; t < TIMEOUT; t++)
        if (inb(STATUS_PORT) & ST_OUT_FULL)
            return 0;
    return -1;
}

static void ctrl_cmd(unsigned char cmd)
{
    wait_input_clear();
    outb(STATUS_PORT, cmd);
}

static void ctrl_data(unsigned char value)
{
    wait_input_clear();
    outb(DATA_PORT, value);
}

static int read_byte(unsigned char *out)
{
    if (wait_output_full())
        return -1;
    *out = inb(DATA_PORT);
    return 0;
}

/* Send one byte to the mouse and wait for its acknowledgement (0xFA) */
static int mouse_send(unsigned char value)
{
    unsigned char ack;

    ctrl_cmd(0xD4);             /* the next byte goes to the mouse */
    ctrl_data(value);
    if (read_byte(&ack))
        return -1;
    return ack == 0xFA ? 0 : -1;
}

int ps2mouse_init(void)
{
    unsigned char cfg;

    st.present = 0;
    st.x = SCREEN_COLS / 2;
    st.y = SCREEN_ROWS / 2;
    st.buttons = 0;
    st.packets = 0;
    phase = 0;

    /* Discard any bytes already waiting */
    for (unsigned int i = 0; i < 16 && (inb(STATUS_PORT) & ST_OUT_FULL); i++)
        inb(DATA_PORT);

    ctrl_cmd(0xA8);             /* enable the mouse port */

    /* Read the controller config, enable the mouse clock, and keep IRQ12
       off while we talk to the mouse, so its replies aren't taken as packets */
    ctrl_cmd(0x20);
    if (read_byte(&cfg))
        return -1;
    cfg &= ~0x20;
    cfg &= ~0x02;
    ctrl_cmd(0x60);
    ctrl_data(cfg);

    if (mouse_send(0xF6))       /* set defaults */
        return -1;
    if (mouse_send(0xF4))       /* start sending movement packets */
        return -1;

    /* The mouse is streaming now. Turn on IRQ12 so its bytes arrive as interrupts. */
    ctrl_cmd(0x20);
    if (read_byte(&cfg))
        return -1;
    cfg |= 0x02;
    ctrl_cmd(0x60);
    ctrl_data(cfg);

    st.present = 1;
    return 0;
}

void ps2mouse_handle(unsigned char b)
{
    if (!st.present)
        return;

    /* Bit 3 is always set in the first byte of a packet. If it isn't,
       we've lost our place, so drop this byte and wait for the next start. */
    if (phase == 0 && !(b & 0x08))
        return;

    packet[phase++] = b;
    if (phase < 3)
        return;
    phase = 0;
    st.packets++;

    unsigned char flags = packet[0];
    unsigned char buttons = flags & 0x07;
    st.buttons = buttons;

    if (buttons != last_buttons) {
        events_push(EV_MOUSE_BUTTON, buttons, st.x, st.y);
        last_buttons = buttons;
    }

    /* Overflow bits mean the movement numbers are unreliable. Skip this packet. */
    if (flags & 0xC0)
        return;

    int dx = packet[1];
    int dy = packet[2];
    if (flags & 0x10)
        dx -= 256;
    if (flags & 0x20)
        dy -= 256;

    /* The mouse reports "up" as positive, but screen rows grow downward */
    fx += dx;
    fy -= dy;

    int old_x = st.x;
    int old_y = st.y;

    /* One text cell per 4 mouse counts, so small movements still add up */
    st.x += fx / 4;
    fx %= 4;
    st.y += fy / 4;
    fy %= 4;

    if (st.x < 0)
        st.x = 0;
    if (st.x > SCREEN_COLS - 1)
        st.x = SCREEN_COLS - 1;
    if (st.y < 0)
        st.y = 0;
    if (st.y > SCREEN_ROWS - 1)
        st.y = SCREEN_ROWS - 1;

    if (st.x != old_x || st.y != old_y)
        events_push(EV_MOUSE_MOVE, 0, st.x, st.y);
}

int ps2mouse_get(struct mouse_state *out)
{
    *out = st;
    return st.present;
}