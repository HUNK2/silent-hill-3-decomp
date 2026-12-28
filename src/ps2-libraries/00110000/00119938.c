typedef struct {
    unsigned char reserved0[0x11c];
    int invalid;
    unsigned char reserved1[0x728];
    int extension_enabled;
} State;
extern short mpeg_ipu_decode_vlc(State *, unsigned);
extern unsigned mpeg_peek_bits(State *, int);
extern void mpeg_skip_bits(State *, unsigned);
extern void mpeg_report_error_format(State *, const char *, ...);
extern const char D_003bbd60[];

/* Accumulate macroblock address increments, including escape codes. */
int mpeg_decode_mb_increment(State *state)
{
    int increment = 0;
    int more;
    do {
        short code = mpeg_ipu_decode_vlc(state, 0);
        switch ((unsigned)code) {
        case 0x23:
            more = 1;
            increment += 33;
            break;
        case 0:
            {
                unsigned extension = mpeg_peek_bits(state, 11);
                if (state->extension_enabled && extension == 15) {
                    mpeg_skip_bits(state, 11);
continue_decode:
                    more = 1;
                    break;
                }
                mpeg_report_error_format(state, D_003bbd60, code);
                state->invalid = 1;
                return 1;
            }
        case 0x22:
            goto continue_decode;
        default:
            increment += code;
            more = 0;
            break;
        }
    } while (more);
    return increment;
}



