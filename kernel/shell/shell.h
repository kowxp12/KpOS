#ifndef SHELL_H
#define SHELL_H

void shell_init(void);
void shell_input(int key);

/* Show the sleep screen and wait for wake_key, or until timeout_ticks pass
   (0 = no timeout). status is shown in the footer. Returns 1 if the key woke it. */
int shell_wait(int wake_key, unsigned int timeout_ticks, const char *status);

#endif