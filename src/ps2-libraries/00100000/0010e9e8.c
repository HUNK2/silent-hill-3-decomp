/* Flush an output stream, following the usual stdio layout. */
typedef struct {
    unsigned char *base;
    int size;
} Buffer;

typedef struct {
    int error;
    char fields[52];
    int initialized;
} Reent;

typedef struct {
    unsigned char *p;
    int r, w;
    short flags, file;
    Buffer bf;
    int lbfsize;
    void *cookie;
    int (*read)(void *, char *, int);
    int (*write)(void *, const char *, int);
    int (*seek)(void *, int, int);
    int (*close)(void *);
    Buffer ub;
    unsigned char *up;
    int ur;
    unsigned char ubuf[3], nbuf[1];
    Buffer lb;
    int blksize, offset;
    Reent *data;
} Stream;

extern Reent *D_0034c978;
extern void FUN_0010ed10(Reent *);
extern int FUN_0010f648(Reent *, int (*)(Stream *));

/* Address of FUN_0010e9e8 itself, named separately so it links as external. */
extern int D_0010e9e8(Stream *);

int FUN_0010e9e8(Stream *fp)
{
    unsigned char *p;
    int n, t;

    if (fp == 0)
        return FUN_0010f648(D_0034c978, D_0010e9e8);

    do {
        if (fp->data == 0)
            fp->data = D_0034c978;
        if (!fp->data->initialized)
            FUN_0010ed10(fp->data);
    } while (0);

    t = fp->flags;
    if ((t & 8) == 0 || (p = fp->bf.base) == 0)
        return 0;
    n = fp->p - p;
    fp->p = p;
    fp->w = t & 3 ? 0 : fp->bf.size;
    while (n > 0) {
        t = fp->write(fp->cookie, (char *)p, n);
        if (t <= 0) {
            fp->flags |= 0x40;
            return -1;
        }
        p += t;
        n -= t;
    }
    return 0;
}
