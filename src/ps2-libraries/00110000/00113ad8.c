/* Format through a temporary buffered stream when the real one is unbuffered.
   Stream layout follows the usual stdio structure. */
typedef struct {
    unsigned char *base;
    int size;
} Buffer;

typedef struct {
    unsigned char *p;
    int r, w;
    short flags, file;
    Buffer bf;
    int lbfsize;
    void *cookie;
    int (*read)(void *, char *, int);
    int (*write)(void *, const char *, int);
    long (*seek)(void *, int, int);
    int (*close)(void *);
    Buffer ub;
    unsigned char *up;
    int ur;
    unsigned char ubuf[3], nbuf[1];
    Buffer lb;
    int blksize, offset;
    struct Reent *data;
} Stream;

extern int vfprintf(Stream *, const char *, char *);
extern int fflush(Stream *);

int __sbprintf(Stream *fp, const char *format, char *arguments)
{
    int result;
    Stream fake;
    unsigned char buffer[1024];

    fake.data = fp->data;
    fake.flags = fp->flags & ~2;
    fake.file = fp->file;
    fake.cookie = fp->cookie;
    fake.write = fp->write;
    fake.bf.base = fake.p = buffer;
    fake.bf.size = fake.w = sizeof(buffer);
    fake.lbfsize = 0;

    result = vfprintf(&fake, format, arguments);
    if (result >= 0 && fflush(&fake))
        result = -1;
    if (fake.flags & 0x40)
        fp->flags |= 0x40;
    return result;
}
