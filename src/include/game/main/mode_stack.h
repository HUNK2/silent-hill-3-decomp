#ifndef SH3_GAME_MAIN_MODE_STACK_H
#define SH3_GAME_MAIN_MODE_STACK_H

/* Functions of game/main/mode_stack.c. */
void mode_stack_set_depth(int x);
int mode_stack_get_depth(void);
unsigned int mode_stack_push(void);
unsigned int mode_stack_pop(void);
void mode_stack_set(int value);
int mode_stack_get(void);
void mode_stack_advance(void);

#endif
