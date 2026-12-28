/* Request fields are named for the corresponding bounds checks. */
typedef struct {
    unsigned char reserved[0xdc];
    int limit_x;
    int limit_y;
    int capacity;
} State;
typedef struct {
    int reserved;
    int x;
    int y;
    int width;
    int height;
} Request;

extern const char D_003bbf38[];
extern int sprintf(char *, const char *, ...);
extern void mpeg_report_error(State *, const char *);

int mpeg_check_image_buffer_size(State *state, const Request *request)
{
    char message[256];
    int valid;
    if (state->limit_y) {
        valid = state->limit_x >= request->x && state->limit_y >= request->y;
    } else {
        valid = state->capacity >= request->width * request->height;
    }
    if (!valid) {
        sprintf(message, D_003bbf38, request->x, request->y);
        mpeg_report_error(state, message);
    }
    return valid;
}
