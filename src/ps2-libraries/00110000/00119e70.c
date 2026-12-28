typedef struct {
    unsigned char reserved[0x13c];
    int pending;
} Slot;
typedef struct {
    unsigned char reserved0[0x150];
    int mode;
    unsigned char reserved1[0x20];
    int kind;
    unsigned char reserved2[0x38];
    int running;
    unsigned char reserved3[0x3dc];
    Slot slots[2];
    int current;
} State;

extern const char D_003bbe20[];
extern void mpeg_report_error(State *, const char *);

int mpeg_decode_skipped_mb(State *state, int *output, int *type, int *paired, int *flags)
{
    int result = 1;
    state->slots[state->current].pending = 1;
    state->running = 1;
    if (state->mode == 2) {
        output[5] = 0;
        output[4] = 0;
        output[1] = 0;
        output[0] = 0;
    }
    if (state->kind == 3) {
        *type = 2;
    } else {
        *type = 1;
        paired[1] = state->kind == 2;
        paired[0] = paired[1];
    }
    if (state->mode == 1) {
        mpeg_report_error(state, D_003bbe20);
        result = 0;
    }
    *flags &= ~1;
    return result;
}

