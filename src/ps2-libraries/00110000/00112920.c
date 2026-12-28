/* The very similar seek wrapper at 001129a0 supplies the stream layout. */
typedef struct {
    char reserved0[0xc];
    unsigned short flags;
    short descriptor;
    char reserved10[0x44];
    int *error;
} Stream;

extern long long _lseek_r(int *, short, int, int);
extern long long _write_r(int *, short, const void *, unsigned);

int __swrite(Stream *stream, const void *buffer, unsigned length)
{
    if (stream->flags & 0x100)
        _lseek_r(stream->error, stream->descriptor, 0, 2);
    *(volatile unsigned short *)&stream->flags &= 0xefff;
    return (int)_write_r(stream->error, stream->descriptor, buffer, length);
}
