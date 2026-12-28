/* Find a free stream slot, following the usual stdio "glue" list layout. */
typedef struct {
    unsigned char *base;
    int size;
} Buffer;

typedef struct Reent Reent;

typedef struct {
    unsigned char *p;
    int r, w;
    short flags, file;
    Buffer bf;
    int lbfsize;
    void *cookie;
    void (*callbacks[4])(void);
    Buffer ub;
    unsigned char *up;
    int ur;
    unsigned char ubuf[3], nbuf[1];
    Buffer lb;
    int blksize, offset;
    Reent *data;
} Stream;

typedef struct Glue {
    struct Glue *next;
    int count;
    Stream *streams;
} Glue;

struct Reent {
    int error;
    char fields[52];
    int initialized;
    char other[412];
    Glue glue;
};

extern void __sinit(Reent *);
extern Glue *__sfmoreglue(Reent *, int);

Stream *__sfp(Reent *d)
{
    Stream *fp;
    int n;
    Glue *g;

    if (!d->initialized)
        __sinit(d);
    for (g = &d->glue;; g = g->next) {
        for (fp = g->streams, n = g->count; --n >= 0; fp++)
            if (fp->flags == 0)
                goto found;
        if (g->next == 0 && (g->next = __sfmoreglue(d, 4)) == 0)
            break;
    }
    d->error = 12;
    return 0;

found:
    fp->flags = 1;
    fp->p = 0;
    fp->w = 0;
    fp->r = 0;
    fp->bf.base = 0;
    fp->bf.size = 0;
    fp->lbfsize = 0;
    fp->file = -1;
    fp->ub.base = 0;
    fp->ub.size = 0;
    fp->lb.base = 0;
    fp->lb.size = 0;
    fp->data = d;
    return fp;
}
