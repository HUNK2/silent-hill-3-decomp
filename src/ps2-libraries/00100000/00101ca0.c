/* Layout is inferred from writes; field meanings remain unknown. */
typedef struct State { int value; int zero; void *start; void *end; char buffer[1]; } State;
extern State D_003c94c0;
State *tty_init_input_queue(int x)
{
    D_003c94c0.value = x;
    D_003c94c0.zero = 0;
    D_003c94c0.end = D_003c94c0.buffer;
    D_003c94c0.start = D_003c94c0.buffer;
    return &D_003c94c0;
}
