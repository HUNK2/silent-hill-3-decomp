typedef struct {
    int ended;
    int frame;
    int active;
    unsigned char reserved0[0xa0];
    int base;
    unsigned char reserved1[0x24];
    int format;
    unsigned char reserved2[0x40];
    int position;
    int reserved3;
    int phase;
    unsigned char reserved4[0x50];
    int kind;
} State;
typedef struct {
    unsigned char reserved0[8];
    int progress;
    unsigned char reserved1[0x34];
    State *state;
} Owner;
extern int mpeg_select_picture_buffers(State *, int);
extern int mpeg_decode_picture_data(State *);
extern int mpeg_next_picture_header(State *);
extern void mpeg_flush_last_picture(Owner *);
extern void mpeg_output_picture(State *, int, int);
extern void mpeg_call_no_data_callback(Owner *);

/* Start the next frame and notify the owner as the stream advances. */
int mpeg_decode_field_pair(Owner *owner, int time, int limit)
{
    State *state = owner->state;
    int decode = 0;
    int ready;
    int result;
    int active;
    int expected_kind;

    state->phase = 0;
    if (limit == -1 || time < limit)
        decode = 1;
    if (!state->active) {
        owner->progress = 0;
        state->active = 1;
    }
    if (mpeg_select_picture_buffers(state, 0) && decode)
        mpeg_decode_picture_data(state);
    active = 1;
    state->phase = active;
    if (!mpeg_next_picture_header(state)) {
        mpeg_flush_last_picture(owner);
        state->ended = active;
        return 0;
    }
    expected_kind = 2;
    if (state->format != 1)
        expected_kind = active;
    if (state->kind != expected_kind)
        return -1;
    ready = mpeg_select_picture_buffers(state, 1) ? active : 0;
    result = 0;
    if (ready && decode)
        result = mpeg_decode_picture_data(state) ? active : 0;
    mpeg_output_picture(state, state->position, state->frame);
    state->phase = 0;
    owner->progress = state->position - state->base;
    ++state->position;
    ++state->frame;
    if (!decode)
        mpeg_call_no_data_callback(owner);
    return result;
}



