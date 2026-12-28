/* Field names describe their use in this cursor update. */
typedef struct {
    unsigned long long pending;
    unsigned int base;
    unsigned int cursor;
    unsigned int state;
    unsigned int reserved14;
    long long byte_offset;
    unsigned int reserved20;
    unsigned int end;
    unsigned int span;
} Stream;

extern void mpeg_bits_skip(Stream *, int);

void mpeg_bits_skip_bytes(Stream *stream, int steps)
{
    unsigned int cursor;
    stream->pending = 0;
    stream->state = 0;
    stream->byte_offset += steps * 8;
    cursor = stream->base + (unsigned int)(stream->byte_offset >> 3);
    stream->cursor = cursor;
    if (cursor >= stream->end)
        stream->cursor = cursor - stream->span;
    mpeg_bits_skip(stream, 0);
}





