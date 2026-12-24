#include "splash.h"
#include "screen.h"

#define COLS      80
#define ROWS      25
#define BAR_W     40
#define BAR_COL   20
#define TITLE_ROW 10
#define BAR_ROW   13
#define FOOT_ROW  16

/* Write a string, return the column after it */
static unsigned int put_str(unsigned int row, unsigned int col,
                            const char *s, unsigned char fg)
{
    while (*s && col < COLS)
        screen_put_at(row * COLS + col++, *s++, fg);
    return col;
}

static unsigned int put_num(unsigned int row, unsigned int col,
                            unsigned int n, unsigned char fg)
{
    char buf[12];
    int i = 0;

    if (n == 0)
        buf[i++] = '0';
    while (n > 0) {
        buf[i++] = (char)('0' + n % 10);
        n /= 10;
    }
    while (i > 0 && col < COLS)
        screen_put_at(row * COLS + col++, buf[--i], fg);
    return col;
}

void splash_draw(unsigned int frame, const char *status,
                 unsigned int secs_left, int timed)
{
    /* Black background everywhere */
    for (unsigned int i = 0; i < COLS * ROWS; i++)
        screen_put_at(i, ' ', 0x00);

    /* Frame border lines above and below the content */
    for (unsigned int c = BAR_COL; c < BAR_COL + BAR_W; c++) {
        screen_put_at(8 * COLS + c, '=', 2);
        screen_put_at(18 * COLS + c, '=', 2);
    }

    /* Title: each letter cycles through bright colors, offset by position */
    const char *title = "K p O S";
    unsigned int tcol = (COLS - 7) / 2;
    for (unsigned int i = 0; title[i]; i++) {
        unsigned char fg = (unsigned char)(9 + (frame + i) % 6);
        screen_put_at(TITLE_ROW * COLS + tcol + i, title[i], fg);
    }

    /* Progress bar: fills left to right, then starts over */
    unsigned int filled = frame % (BAR_W + 1);
    for (unsigned int k = 0; k < BAR_W; k++) {
        if (k < filled)
            screen_put_at(BAR_ROW * COLS + BAR_COL + k, '#', 10);
        else
            screen_put_at(BAR_ROW * COLS + BAR_COL + k, '.', 8);
    }

    /* Footer: status, optional countdown, and the wake key */
    unsigned int col = BAR_COL;
    col = put_str(FOOT_ROW, col, status, 7);
    if (timed) {
        col = put_str(FOOT_ROW, col, " - wakes in ", 7);
        col = put_num(FOOT_ROW, col, secs_left, 7);
        col = put_str(FOOT_ROW, col, "s", 7);
    }
    put_str(FOOT_ROW, col, " - press Space", 7);
}