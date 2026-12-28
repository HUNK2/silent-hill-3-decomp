#ifndef SH3_GAME_MAIN_INTERRUPT_WRAPPERS_H
#define SH3_GAME_MAIN_INTERRUPT_WRAPPERS_H

/* Functions of game/main/interrupt_wrappers.c. */
int alarm_set(int x, int unused2, int unused3);
int interrupt_add_handler(int i, char *a, char *b, char *c, int d);

#endif
