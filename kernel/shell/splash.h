#ifndef SPLASH_H
#define SPLASH_H

/* Draw one frame of the sleep/suspend screen. frame drives the animation. */
void splash_draw(unsigned int frame, const char *status,
                 unsigned int secs_left, int timed);

#endif