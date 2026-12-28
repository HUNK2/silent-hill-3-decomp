/* newlib mallocr.c, _free_r, with Doug Lea's bin, unlink and frontlink macros
   written out. D_0034c988 is av_: bin i is a chunk whose links overlay
   av_[2*i+2] and av_[2*i+3]. Bin 0 holds top and the bin-block bitmap, and
   bin 1 is the last remainder. */
typedef struct Chunk {
    unsigned int prev_size;
    unsigned int size;
    struct Chunk *fd;
    struct Chunk *bk;
} Chunk;

extern Chunk *D_0034c988[];
extern unsigned long long D_0034cd90; /* trim_threshold */
extern unsigned long long D_0034cd98; /* top_pad */
extern void __malloc_lock(void *);
extern void __malloc_unlock(void *);
extern int _malloc_trim_r(void *, unsigned int);

void _free_r(void *reent, void *memory)
{
    Chunk *p;
    unsigned int head;
    unsigned int size;
    int index;
    Chunk *next;
    unsigned int nextSize;
    unsigned int prevSize;
    Chunk *back;
    Chunk *front;
    int isLastRemainder;

    if (memory == 0)
        return;

    __malloc_lock(reent);
    p = (Chunk *)((char *)memory - 8);
    head = p->size;
    size = head & ~1;
    next = (Chunk *)((char *)p + size);
    nextSize = next->size & ~3;

    if (next == ((Chunk *)((char *)&D_0034c988[2 * (0) + 2] - 8))->fd) {
        size += nextSize;
        if (!(head & 1)) {
            prevSize = p->prev_size;
            p = (Chunk *)((char *)p - prevSize);
            size += prevSize;
            back = p->bk;
            front = p->fd;
            front->bk = back;
            back->fd = front;
        }
        p->size = size | 1;
        ((Chunk *)((char *)&D_0034c988[2 * (0) + 2] - 8))->fd = p;
        if ((unsigned long long)size >= D_0034cd90)
            _malloc_trim_r(reent, D_0034cd98);
        __malloc_unlock(reent);
        return;
    }

    next->size = nextSize;
    isLastRemainder = 0;

    if (!(head & 1)) {
        prevSize = p->prev_size;
        p = (Chunk *)((char *)p - prevSize);
        size += prevSize;
        if (p->fd == ((Chunk *)((char *)&D_0034c988[2 * (1) + 2] - 8))) {
            isLastRemainder = 1;
        } else {
            back = p->bk;
            front = p->fd;
            front->bk = back;
            back->fd = front;
        }
    }

    if (!(((Chunk *)((char *)next + nextSize))->size & 1)) {
        size += nextSize;
        if (!isLastRemainder && next->fd == ((Chunk *)((char *)&D_0034c988[2 * (1) + 2] - 8))) {
            isLastRemainder = 1;
            ((Chunk *)((char *)&D_0034c988[2 * (1) + 2] - 8))->fd = ((Chunk *)((char *)&D_0034c988[2 * (1) + 2] - 8))->bk = p;
            p->fd = p->bk = ((Chunk *)((char *)&D_0034c988[2 * (1) + 2] - 8));
        } else {
            back = next->bk;
            front = next->fd;
            front->bk = back;
            back->fd = front;
        }
    }

    p->size = size | 1;
    ((Chunk *)((char *)p + size))->prev_size = size;

    if (!isLastRemainder) {
        if (size < 512) {
            index = (unsigned long long)size >> 3;
            ((Chunk *)((char *)&D_0034c988[2 * (0) + 2] - 8))->size |= (unsigned long long)1 << (index / 4);
            back = ((Chunk *)((char *)&D_0034c988[2 * (index) + 2] - 8));
            front = back->fd;
            p->bk = back;
            p->fd = front;
            front->bk = back->fd = p;
        } else {
            index = ((unsigned long long)size >> 9) == 0 ? ((unsigned long long)size >> 3)
                : ((unsigned long long)size >> 9) <= 4 ? 56 + ((unsigned long long)size >> 6)
                : ((unsigned long long)size >> 9) <= 20 ? 91 + ((unsigned long long)size >> 9)
                : ((unsigned long long)size >> 9) <= 84 ? 110 + ((unsigned long long)size >> 12)
                : ((unsigned long long)size >> 9) <= 340 ? 119 + ((unsigned long long)size >> 15)
                : ((unsigned long long)size >> 9) <= 1364 ? 124 + ((unsigned long long)size >> 18)
                : 126;
            back = ((Chunk *)((char *)&D_0034c988[2 * (index) + 2] - 8));
            front = back->fd;
            if (front == back) {
                ((Chunk *)((char *)&D_0034c988[2 * (0) + 2] - 8))->size |= (unsigned long long)1 << (index / 4);
            } else {
                while (front != back && size < (front->size & ~3))
                    front = front->fd;
                back = front->bk;
            }
            p->bk = back;
            p->fd = front;
            front->bk = back->fd = p;
        }
    }
    __malloc_unlock(reent);
}
