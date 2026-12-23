#ifndef INPUT_QUEUE_H
#define INPUT_QUEUE_H

enum event_type {
    EV_KEY = 1,
    EV_MOUSE_MOVE,
    EV_MOUSE_BUTTON,
};

struct event {
    unsigned char type;
    unsigned int  code;     /* key value, or button bitmask */
    int           x, y;     /* mouse position */
    unsigned int  tick;     /* timer tick when it happened */
};

/* Called by the keyboard and mouse drivers */
void events_push(unsigned char type, unsigned int code, int x, int y);

/* Called by the consumer (the desktop later). Returns 1 if an event was read. */
int events_pop(struct event *out);

unsigned int events_queued(void);
unsigned int events_dropped(void);

/* The most recent events, newest last. Does not remove them from the queue. */
unsigned int events_recent(struct event *out, unsigned int max);

#endif