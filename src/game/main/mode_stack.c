/* main/mode_stack: 0x0012cf80 to 0x0012d0a0. The grouping is well supported. */

#include "game/main/mode_stack.h"

typedef struct {
    int depth;
    int steps[16];
    int other[16];
} State;

extern int mode_stack_steps[];

/* Global address and signature provisional. */ void mode_stack_set_depth(int x) { *(int *)0x34eca0 = x; }

/* Global address and signature provisional. */ int mode_stack_get_depth(void) { return *(int *)0x34eca0; }

unsigned int mode_stack_push(void) {
    extern volatile unsigned int mode_stack_depth; mode_stack_depth++; return mode_stack_depth; }

unsigned int mode_stack_pop(void) {
    extern volatile unsigned int mode_stack_depth; mode_stack_depth--; return mode_stack_depth; }

void mode_stack_set(int value)
{
    extern State mode_stack_depth;
    int i;
    mode_stack_depth.steps[mode_stack_depth.depth] = value;
    for (i = mode_stack_depth.depth + 1; i < 16; ++i)
        mode_stack_depth.steps[i] = 0;
    for (i = mode_stack_depth.depth; i < 16; ++i)
        mode_stack_depth.other[i] = 0;
}

int mode_stack_get(void) {
    extern int mode_stack_depth; return mode_stack_steps[mode_stack_depth]; }

void mode_stack_advance(void)
{
    int result0;

    result0 = mode_stack_get();
    mode_stack_set((result0 + 1));
}
