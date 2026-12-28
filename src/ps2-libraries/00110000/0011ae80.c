typedef struct {
    int operation;
    long long first;
    long long second;
} Request;
typedef struct CallbackOwner CallbackOwner;
typedef struct {
    unsigned char reserved0[0x150];
    int mode;
    unsigned char reserved1[0x6d4];
    long long first;
    long long second;
    unsigned char reserved2[0x20];
    CallbackOwner *callback_owner;
} State;
extern void mpeg_next_start_code(State *);
extern unsigned mpeg_get_bits(State *, int);
extern void mpeg_parse_sequence_header(State *);
extern void mpeg_parse_gop_header(State *);
extern void mpeg_parse_picture_header(State *);
extern int mpeg_dispatch_callback(CallbackOwner *, Request *);

/* Dispatch MPEG start codes until a picture or sequence end is reached. */
int mpeg_next_picture_header(State *state)
{
    Request request;
    for (;;) {
        mpeg_next_start_code(state);
        switch (mpeg_get_bits(state, 32)) {
        case 0x1b3:
            mpeg_parse_sequence_header(state);
            break;
        case 0x1b8:
            mpeg_parse_gop_header(state);
            break;
        case 0x100:
            mpeg_parse_picture_header(state);
            request.operation = 5;
            request.first = -1;
            request.second = -1;
            mpeg_dispatch_callback(state->callback_owner, &request);
            state->first = request.first;
            state->second = request.second;
            return state->mode;
        case 0x1b7:
            return 0;
        default:
            break;
        }
    }
}
