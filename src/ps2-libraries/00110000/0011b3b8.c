/* Field meanings are provisional. */
typedef struct {
    unsigned char reserved0[0x150];
    int mode;
    unsigned char reserved1[0x1ac - 0x154];
    int position;
    unsigned char reserved2[0x84c - 0x1b0];
    int base;
    int maximum;
    int wrap;
} State;

int mpeg_unwrap_temporal_reference(State *state, int distance)
{
    int wrap = 0;
    int previous = 0;
    int maximum;
    if (state->mode != 3 && distance != 0) {
        if (distance < 0)
            wrap = (state->wrap == 0);
        state->wrap = 0;
        previous = distance;
    }
    state->position = state->base + distance;
    if (wrap && previous >= distance)
        state->position += 0x400;
    maximum = state->maximum;
    if (maximum < state->position)
        maximum = state->position;
    state->maximum = maximum;
    return maximum;
}
