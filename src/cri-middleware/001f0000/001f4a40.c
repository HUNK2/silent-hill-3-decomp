/* The field roles are inferred from the observed differences. */
typedef struct {
    char reserved0[0x18];
    unsigned cursor;
    char reserved1[0x20];
    void *state;
    unsigned end;
    char reserved2[0x44];
    unsigned origin;
    unsigned position;
} Stream;

void *adxb_get_default_output(Stream *stream, unsigned *position, unsigned *remaining, unsigned *cursor)
{
    *position = stream->position;
    *remaining = stream->end - stream->position;
    *cursor = stream->cursor - stream->origin;
    return stream->state;
}
