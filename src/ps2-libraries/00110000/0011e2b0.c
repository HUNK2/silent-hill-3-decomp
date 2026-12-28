/* Reserve bytes at the next aligned offset if the buffer has room. */
typedef struct {
    unsigned int start, size, cursor;
} Buffer;
extern const char D_003bbfe8[];
extern void mpeg_report_error(void *, const char *);

unsigned int mpeg_arena_alloc(void *context, Buffer *buffer, unsigned int bytes, unsigned int alignment)
{
    unsigned int cursor = buffer->cursor;
    unsigned int size = buffer->size;
    unsigned int start = buffer->start;
    unsigned int aligned = (cursor + alignment - 1) / alignment * alignment;
    unsigned int end = aligned + bytes;
    if (start + size >= end) {
        buffer->cursor = end;
    } else {
        mpeg_report_error(context, D_003bbfe8);
        aligned = 0;
    }
    return aligned;
}


