typedef struct {
    unsigned char reserved0[0x11c];
    int invalid;
    unsigned char reserved1[0xc];
    int width;
    unsigned char reserved2[0x80];
    int ready;
} State;
extern void mpeg_next_start_code(State *, int);
extern int mpeg_peek_bits(State *, int);
extern void mpeg_skip_bits(State *, int);
extern int mpeg_read_slice_header(State *);
extern int mpeg_decode_mb_increment(State *);
extern void mpeg_report_error_format(State *, const char *, ...);
extern void mpeg_report_error(State *, const char *);
extern const char D_003bbdb8[], D_003bbde0[];

int _sliceA0(State *state, int input, int *offset, int *result, int *fields)
{
    int code, high, low;
    state->invalid = 0;
    mpeg_next_start_code(state, input);
    code = mpeg_peek_bits(state, 32);
    if ((unsigned)code - 0x101u >= 0xafu) {
        mpeg_report_error_format(state, D_003bbdb8, code);
        return 2;
    }
    mpeg_skip_bits(state, 32);
    high = mpeg_read_slice_header(state);
    low = mpeg_decode_mb_increment(state);
    *result = low;
    if (state->invalid) {
        mpeg_report_error(state, D_003bbde0);
        return 1;
    }
    *offset = (high * 128 + (code & 255) - 1) * state->width + low - 1;
    *result = 1;
    state->ready = 1;
    fields[5] = 0;
    fields[4] = 0;
    fields[1] = 0;
    fields[0] = 0;
    fields[7] = 0;
    fields[6] = 0;
    fields[3] = 0;
    fields[2] = 0;
    return 0;
}

