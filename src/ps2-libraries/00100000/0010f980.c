/* newlib mallocr.c, malloc_extend_top, with Doug Lea's chunk macros written
   out. D_0034c988 is av_, whose bin 0 holds the top chunk in fd. Sizes are
   32-bit and unsigned long is 64-bit. */
typedef struct Chunk {
    unsigned int prev_size;
    unsigned int size;
    struct Chunk *fd;
    struct Chunk *bk;
} Chunk;

extern Chunk *D_0034c988[];
extern unsigned long D_0034cd98; /* top_pad */
extern char *D_0034cda0;         /* sbrk_base, or -1 */
extern unsigned long D_0034cda8; /* max_sbrked_mem */
extern unsigned long D_0034cdb0; /* max_total_mem */
extern struct {
    int arena, other[9];
} D_0034cdb8;                    /* mallinfo: arena is the current break memory */
extern char *_sbrk_r(void *, int);
extern void _free_r(void *, void *);

void malloc_extend_top(void *reent, unsigned int nb)
{
    char *brk;
    unsigned int front_misalign;
    unsigned int correction;
    char *new_brk;
    unsigned int top_size;

    Chunk *old_top = (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd);
    unsigned int old_top_size = ((old_top)->size & ~3);
    char *old_end = (char *)(((Chunk *)(((char *)(old_top)) + (old_top_size))));

    /* Pad request with top_pad plus minimal overhead */
    unsigned int sbrk_size = nb + D_0034cd98 + 16;
    unsigned long pagesz = 4096;

    /* If not the first time through, round to preserve page boundary */
    if (D_0034cda0 != (char *)(-1))
        sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);

    brk = _sbrk_r(reent, sbrk_size);

    /* Fail if sbrk failed or if a foreign sbrk call killed our space */
    if (brk == (char *)(-1) || (brk < old_end && old_top != (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8)))))
        return;

    (D_0034cdb8.arena) += sbrk_size;

    if (brk == old_end) { /* can just add bytes to current top */
        top_size = sbrk_size + old_top_size;
        (((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size = (top_size | 1));
    } else {
        if (D_0034cda0 == (char *)(-1)) /* first time through: record base */
            D_0034cda0 = brk;
        else /* someone else called sbrk: count those bytes */
            (D_0034cdb8.arena) += brk - (char *)old_end;

        /* Guarantee alignment of first new chunk made from this space */
        front_misalign = (unsigned int)((void *)((char *)(brk) + 8)) & 15;
        if (front_misalign > 0) {
            correction = 16 - front_misalign;
            brk += correction;
        } else
            correction = 0;

        /* Guarantee the next brk will be at a page boundary */
        correction += pagesz - ((unsigned int)(brk + sbrk_size) & (pagesz - 1));

        new_brk = _sbrk_r(reent, correction);
        if (new_brk == (char *)(-1))
            return;

        (D_0034cdb8.arena) += correction;

        (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd) = (Chunk *)brk;
        top_size = new_brk - brk + correction;
        (((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size = (top_size | 1));

        if (old_top != (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8)))) {
            /* If not enough space to do this, then user did something wrong */
            if (old_top_size < 16) {
                (((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size = (1)); /* will force null return from malloc */
                return;
            }

            old_top_size = (old_top_size - 12) & ~15;
            ((old_top)->size = (((old_top)->size & 1) | (old_top_size)));
            ((Chunk *)(((char *)(old_top)) + (old_top_size)))->size = 5;
            ((Chunk *)(((char *)(old_top)) + (old_top_size + 4)))->size = 5;
            if (old_top_size >= 16)
                _free_r(reent, ((void *)((char *)(old_top) + 8)));
        }
    }

    if ((unsigned long)(D_0034cdb8.arena) > D_0034cda8)
        D_0034cda8 = (D_0034cdb8.arena);
    if ((unsigned long)(D_0034cdb8.arena) > D_0034cdb0)
        D_0034cdb0 = (D_0034cdb8.arena);
}

