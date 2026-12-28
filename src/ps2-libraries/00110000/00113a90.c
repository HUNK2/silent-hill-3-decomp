/* The state layout is inferred from the cleared fields. */
extern int __sfvwrite(void *, int *);

int candidate(void *p, int *state)
{
    int result;

    if (!state[2]) {
        state[1] = 0;
        return 0;
    }
    result = __sfvwrite(p, state);
    state[2] = 0;
    state[1] = 0;
    return result;
}
