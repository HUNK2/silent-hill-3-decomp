/* The two arrays hold the 16-bit values read for each component. */
typedef struct {
    unsigned char reserved0[0x13c];
    int override;
    unsigned char reserved1[0x34];
    int kind;
    int triple;
    unsigned char reserved2[8];
    int components_present;
    unsigned char reserved3[4];
    int first[3];
    int second[3];
} State;
extern int mpeg_get_bits(State *, int);

void mpeg_parse_picture_display_ext(State *state)
{
    int count, i;
    if (state->override) {
        if (!state->components_present)
            goto single_component;
        count = 2;
        if (state->triple)
            count = 3;
    } else if (state->kind != 3) {
single_component:
        count = 1;
    } else {
        count = 2;
        if (state->components_present)
            count = state->kind;
    }
    for (i = 0; i < count; ++i) {
        state->first[i] = mpeg_get_bits(state, 16);
        mpeg_get_bits(state, 1);
        state->second[i] = mpeg_get_bits(state, 16);
        mpeg_get_bits(state, 1);
    }
}

