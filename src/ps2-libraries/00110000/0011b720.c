typedef struct { unsigned char reserved[0x28]; int ready; } Surface;
typedef struct {
    unsigned char reserved0[0x120];
    int warning_pending;
    unsigned char reserved1[0x50];
    int kind;
    unsigned char reserved2[0x48];
    Surface *default_surface;
    unsigned char reserved3[0xc];
    Surface *first_surface;
    unsigned char reserved4[0xc];
    Surface *second_surface;
} State;

extern const char D_003bbef8[], D_003bbf18[];
extern void mpeg_report_error(State *, const char *);
extern int mpeg_decode_picture_slices(State *);

int mpeg_decode_picture_data(State *state)
{
    Surface *surface;
    int result;
    if (state->kind == 3 && state->warning_pending) {
        mpeg_report_error(state, D_003bbef8);
        state->warning_pending = 0;
    }
    switch (state->kind) {
    case 3:
        surface = state->default_surface;
        break;
    case 1:
        surface = state->first_surface;
        break;
    case 2:
        surface = state->second_surface;
        break;
    default:
        surface = state->default_surface;
        mpeg_report_error(state, D_003bbf18);
        break;
    }
    result = mpeg_decode_picture_slices(state);
    if (result)
        surface->ready = 1;
    return result;
}

