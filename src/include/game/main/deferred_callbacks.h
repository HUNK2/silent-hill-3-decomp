#ifndef SH3_GAME_MAIN_DEFERRED_CALLBACKS_H
#define SH3_GAME_MAIN_DEFERRED_CALLBACKS_H

/* Functions of game/main/deferred_callbacks.c. */
void deferred_callback_init(void);
void deferred_callback_run_numbered(int arg0);
void deferred_callback_add(int(*callback)(void *), void *argument, int atFront);
void deferred_callback_run_frame(void);

#endif
