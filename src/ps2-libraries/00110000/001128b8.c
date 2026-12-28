/* Stream layout and field meanings are provisional. */
typedef struct {
    char reserved0[0xc];
    unsigned short flags;
    short descriptor;
    char reserved10[0x40];
    int position;
    int *error;
} Stream;

extern long long _read_r(int *, short, void *, unsigned);

int __sread(Stream *stream, void *buffer, unsigned length)
{
    int count = _read_r(stream->error, stream->descriptor, buffer, length);
    if (count >= 0)
        stream->position += count;
    else
        stream->flags &= 0xefff;
    return count;
}

