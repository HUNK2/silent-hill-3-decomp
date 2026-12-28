/* Field names describe their observed use in advancing a surface. */
typedef struct {
    int reserved0;
    int frame;
    int active;
    unsigned char reserved1[0xa0];
    int base;
    unsigned char reserved2[0x68];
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
extern void mpeg_call_no_data_callback(Owner *);
extern void mpeg_output_picture(State *, int, int);

int mpeg_decode_frame_picture(Owner *owner, int time, int limit)
{
    State *state = owner->state;
    int drained = 0;
    int result;

    if (limit == -1 || time < limit) {
        if (!state->active) {
            owner->progress = 0;
            state->active = 1;
        }
        {
            int ready = mpeg_select_picture_buffers(state, 0);
            int completed = 0;
            if (ready)
                completed = mpeg_decode_picture_data(state) != 0;
            result = completed;
        }
    } else {
        result = mpeg_select_picture_buffers(state, 0);
        drained = 1;
        mpeg_call_no_data_callback(owner);
    }
    mpeg_output_picture(state, state->position, state->frame);
    if (state->kind != 3 && !drained)
        state->phase = state->phase == 0;
    owner->progress = state->position - state->base;
    if (!state->phase) {
        ++state->position;
        ++state->frame;
    }
    return result;
}


