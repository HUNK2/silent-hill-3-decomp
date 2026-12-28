/* Report the active stream position relative to its stored origin. */
typedef struct Stream Stream;
typedef struct {
    int flags, reserved;
    Stream *stream;
    int state;
    unsigned origin;
} File;
extern unsigned cvFsTell(Stream *);

unsigned adxstm_tell(const File *file)
{
    if (file->stream)
        return cvFsTell(file->stream) - file->origin;
    return 0;
}
