/* The state names describe usage in this request-completion sequence. */
typedef struct {
    unsigned char reserved0[0x12c];
    int width;
    int height;
    unsigned char reserved1[0x40];
    int kind;
    unsigned char reserved2[0x698];
    int slot;
    int position;
} State;
extern int mpeg_decode_slice(State *, int);
extern void mpeg_ipu_wait_idle(State *);
extern int mpeg_ipu_wait_bdec(State *);
extern void mpeg_mc_reconstruct(State *, int);
extern const char D_003bbd98[];
extern void mpeg_report_error(State *, const char *);

int mpeg_decode_picture_slices(State *state)
{
    int count, status;
    int done;
    state->slot = 0;
    state->position = 0;
    count = state->width * state->height;
    if (state->kind != 3)
        count >>= 1;
    while (1) {
        status = mpeg_decode_slice(state, count);
        if (status == 1)
            continue;
        if (status != 3)
            break;
    }

    mpeg_ipu_wait_idle(state);
    if (!mpeg_ipu_wait_bdec(state))
        status = 2;
    while ((*(volatile unsigned *)0x1000d400 >> 8) & 1) {
    }
    if (status == 0)
        mpeg_mc_reconstruct(state, state->slot == 0);
    if (status == 1 || status == 2)
        mpeg_report_error(state, D_003bbd98);
    return status == 0;
}
