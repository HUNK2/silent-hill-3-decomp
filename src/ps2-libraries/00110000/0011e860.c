/* These addresses identify regions of the PS2 scratchpad. */
typedef struct {
    unsigned char p0[0x590];
    void *first;
    void *second;
    unsigned char p1[0x6d0 - 0x598];
    void *third;
    void *fourth;
    unsigned char p2[0x810 - 0x6d8];
    unsigned state;
} ScratchState;
extern void mpeg_ipu_set_mpeg1(int);

void mpeg_init_scratchpad_layout(ScratchState *state)
{
    register char *scratch = (char *)0x70000000;
    mpeg_ipu_set_mpeg1(1);
    state->first = scratch;
    state->second = scratch + 0x1800;
    state->third = scratch + 0x1b00;
    state->fourth = scratch + 0x3300;
    state->state = 0;
}
