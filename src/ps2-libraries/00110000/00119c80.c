typedef struct {
    unsigned char reserved[0x13c];
    int used;
} Buffer;

typedef struct {
    unsigned char reserved0[0x11c];
    int invalid;
    unsigned char reserved1[0x470];
    Buffer buffers[2];
    int active;
} State;

extern int _sliceA0(State *, int, int *, int *, int *);
extern int mpeg_ipu_wait_bdec(State *);
extern int mpeg_peek_bits(State *, int);
extern int mpeg_decode_mb_increment(State *);
extern void mpeg_report_error(State *, const char *);
extern int mpeg_decode_macroblock(State *, int *, int *, int *, int *, int *, int *);
extern int mpeg_decode_skipped_mb(State *, int *, int *, int *, int *);
extern int mpeg_process_macroblock(State *, int, int, int, int, int *, int *, int *);
extern void mpeg_mc_reconstruct(State *, int);
extern const char D_003bbe00[];

int mpeg_decode_slice(State *state, int limit)
{
    int fields[8], motion[4], previous[4];
    int offset = 0, run = 0;
    int flags, mode, auxiliary;
    int outcome = _sliceA0(state, limit, &offset, &run, fields);

    if (outcome != 0)
        return outcome;
    state->invalid = 0;
    for (;;) {
        if (offset >= limit)
            return 0;
        state->buffers[state->active].used = 0;
        if (!mpeg_ipu_wait_bdec(state))
            return 2;
        if (run == 0) {
            if (!mpeg_peek_bits(state, 23) || state->invalid) {
                state->invalid = 0;
                return 3;
            }
            run = mpeg_decode_mb_increment(state);
            if (state->invalid) {
                state->invalid = 0;
                return 1;
            }
        }
        if (offset >= limit) {
            mpeg_report_error(state, D_003bbe00);
            return 2;
        }
        if (run == 1) {
            if (!mpeg_decode_macroblock(state, &flags, &mode, &auxiliary, fields, motion, previous)) {
                state->invalid = 0;
                return 1;
            }
        } else {
            if (!mpeg_decode_skipped_mb(state, fields, &mode, motion, &flags)) {
                state->invalid = 0;
                return 2;
            }
        }
        if (!mpeg_process_macroblock(state, offset, run, flags, mode, fields, motion, previous)) {
            state->invalid = 0;
            return 2;
        }
        if (offset != 0)
            mpeg_mc_reconstruct(state, state->active ^ 1);
        ++offset;
        state->active ^= 1;
        --run;
    }
}
