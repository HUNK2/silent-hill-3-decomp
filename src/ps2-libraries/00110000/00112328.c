/* The wrapper promotes the SDK result and publishes errors through the state slot. */
typedef struct { int last_error; } IoState;

extern int D_01f6d5e8;
extern int read(int, int, int);

long _read_r(IoState *state, int descriptor, int address, int size)
{
    long result;

    D_01f6d5e8 = 0;
    if ((result = read(descriptor, address, size)) == -1 && D_01f6d5e8)
        state->last_error = D_01f6d5e8;
    return result;
}
