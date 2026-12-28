/* Stream layout and field meanings are provisional. */
typedef struct {
    char reserved0[0xc];
    unsigned short flags;
    short descriptor;
    char reserved10[0x40];
    int position;
    int *error;
} Stream;

extern long long _lseek_r(int *, short, int, int);

long long __sseek(Stream *stream, int offset, int origin)
{
    long long result = _lseek_r(stream->error, stream->descriptor, offset, origin);
    int position = (int)result;
    if (result == -1)
        stream->flags &= 0xefff;
    else {
        stream->position = position;
        stream->flags |= 0x1000;
    }
    return result;
}




