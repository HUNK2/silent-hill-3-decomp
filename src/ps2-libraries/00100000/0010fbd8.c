/* newlib mallocr.c, _malloc_r, with Doug Lea's bin and chunk macros written
   out. D_0034c988 is av_: bin i is a chunk whose links overlay av_[2*i+2] and
   av_[2*i+3]. Bin 0 holds top and the bin-block bitmap, bin 1 is the last
   remainder. Sizes are 32-bit, differences are 64-bit longs, and chunks are
   aligned to 16 bytes. */
typedef struct Chunk {
    unsigned int prev_size;
    unsigned int size;
    struct Chunk *fd;
    struct Chunk *bk;
} Chunk;

extern Chunk *D_0034c988[];
extern void __malloc_lock(void *);
extern void __malloc_unlock(void *);
extern void malloc_extend_top(void *, unsigned int);

void *_malloc_r(void *reent, unsigned int bytes)
{
    Chunk *victim;
    unsigned int victim_size;
    int idx;
    Chunk *bin;
    Chunk *remainder;
    long long remainder_size;
    int remainder_index;
    unsigned long long block;
    int startidx;
    Chunk *fwd;
    Chunk *bck;
    Chunk *q;

    unsigned int nb = (((unsigned long long)((bytes) + 19) < (unsigned long long)31) ? 16 : (((bytes) + 19) & ~15));

    __malloc_lock(reent);

    /* Check for exact match in a bin */
    if (nb < 504) {
        idx = (((unsigned long long)(nb)) >> 3);
        q = ((Chunk *)((char *)&(D_0034c988[2 * (idx) + 2]) - 8));
        victim = ((q)->bk);
        if (victim != q) {
            victim_size = ((victim)->size & ~3);
            bck = victim->bk;
fwd = victim->fd;
fwd->bk = bck;
bck->fd = fwd;
            (((Chunk *)(((char *)(victim)) + (victim_size)))->size |= 1);
            __malloc_unlock(reent);
            return ((void *)((char *)(victim) + 8));
        }
        idx += 2; /* two bins have been scanned */
    } else {
        idx = ((((unsigned long long)(nb)) >> 9) == 0 ? (((unsigned long long)(nb)) >> 3) :
            (((unsigned long long)(nb)) >> 9) <= 4 ? 56 + (((unsigned long long)(nb)) >> 6) :
            (((unsigned long long)(nb)) >> 9) <= 20 ? 91 + (((unsigned long long)(nb)) >> 9) :
            (((unsigned long long)(nb)) >> 9) <= 84 ? 110 + (((unsigned long long)(nb)) >> 12) :
            (((unsigned long long)(nb)) >> 9) <= 340 ? 119 + (((unsigned long long)(nb)) >> 15) :
            (((unsigned long long)(nb)) >> 9) <= 1364 ? 124 + (((unsigned long long)(nb)) >> 18) :
            126);
        bin = ((Chunk *)((char *)&(D_0034c988[2 * (idx) + 2]) - 8));

        for (victim = ((bin)->bk); victim != bin; victim = victim->bk) {
            victim_size = ((victim)->size & ~3);
            remainder_size = ((victim_size) < (nb) ? -(long long)((nb) - (victim_size)) : (long long)((victim_size) - (nb)));

            if (remainder_size >= 16) { /* too big */
                --idx; /* rescan this bin after checking the last remainder */
                break;
            } else if (remainder_size >= 0) { /* exact fit */
                bck = victim->bk;
fwd = victim->fd;
fwd->bk = bck;
bck->fd = fwd;
                (((Chunk *)(((char *)(victim)) + (victim_size)))->size |= 1);
                __malloc_unlock(reent);
                return ((void *)((char *)(victim) + 8));
            }
        }
        ++idx;
    }

    /* Try to use the last split-off remainder */
    if ((victim = (((Chunk *)((char *)&(D_0034c988[2 * (1) + 2]) - 8)))->fd) != (((Chunk *)((char *)&(D_0034c988[2 * (1) + 2]) - 8)))) {
        victim_size = ((victim)->size & ~3);
        remainder_size = ((victim_size) < (nb) ? -(long long)((nb) - (victim_size)) : (long long)((victim_size) - (nb)));

        if (remainder_size >= 16) { /* re-split */
            remainder = ((Chunk *)(((char *)(victim)) + (nb)));
            ((victim)->size = (nb | 1));
            (((Chunk *)((char *)&(D_0034c988[2 * (1) + 2]) - 8)))->fd = (((Chunk *)((char *)&(D_0034c988[2 * (1) + 2]) - 8)))->bk = remainder;
remainder->fd = remainder->bk = (((Chunk *)((char *)&(D_0034c988[2 * (1) + 2]) - 8)));
            ((remainder)->size = (remainder_size | 1));
            (((Chunk *)((char *)(remainder) + (remainder_size)))->prev_size = (remainder_size));
            __malloc_unlock(reent);
            return ((void *)((char *)(victim) + 8));
        }

        ((((Chunk *)((char *)&(D_0034c988[2 * (1) + 2]) - 8)))->fd = (((Chunk *)((char *)&(D_0034c988[2 * (1) + 2]) - 8)))->bk = (((Chunk *)((char *)&(D_0034c988[2 * (1) + 2]) - 8))));

        if (remainder_size >= 0) { /* exhaust */
            (((Chunk *)(((char *)(victim)) + (victim_size)))->size |= 1);
            __malloc_unlock(reent);
            return ((void *)((char *)(victim) + 8));
        }

        /* Else place in bin */
        if (victim_size < 512) {
            remainder_index = (((unsigned long long)(victim_size)) >> 3);
            ((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->size) |= ((unsigned long long)1 << (remainder_index / 4)));
            bck = ((Chunk *)((char *)&(D_0034c988[2 * (remainder_index) + 2]) - 8));
            fwd = bck->fd;
            victim->bk = bck;
            victim->fd = fwd;
            fwd->bk = bck->fd = victim;
        } else {
            remainder_index = ((((unsigned long long)(victim_size)) >> 9) == 0 ? (((unsigned long long)(victim_size)) >> 3) :
            (((unsigned long long)(victim_size)) >> 9) <= 4 ? 56 + (((unsigned long long)(victim_size)) >> 6) :
            (((unsigned long long)(victim_size)) >> 9) <= 20 ? 91 + (((unsigned long long)(victim_size)) >> 9) :
            (((unsigned long long)(victim_size)) >> 9) <= 84 ? 110 + (((unsigned long long)(victim_size)) >> 12) :
            (((unsigned long long)(victim_size)) >> 9) <= 340 ? 119 + (((unsigned long long)(victim_size)) >> 15) :
            (((unsigned long long)(victim_size)) >> 9) <= 1364 ? 124 + (((unsigned long long)(victim_size)) >> 18) :
            126);
            bck = ((Chunk *)((char *)&(D_0034c988[2 * (remainder_index) + 2]) - 8));
            fwd = bck->fd;
            if (fwd == bck) {
                ((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->size) |= ((unsigned long long)1 << (remainder_index / 4)));
            } else {
                while (fwd != bck && victim_size < ((fwd)->size & ~3))
                    fwd = fwd->fd;
                bck = fwd->bk;
            }
            victim->bk = bck;
            victim->fd = fwd;
            fwd->bk = bck->fd = victim;
        };
    }

    /* Search the possibly nonempty blocks that are big enough */
    if ((block = ((unsigned long long)1 << (idx / 4))) <= (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->size)) {
        /* Get to the first marked block */
        if ((block & (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->size)) == 0) {
            idx = (idx & ~(4 - 1)) + 4;
            block <<= 1;
            while ((block & (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->size)) == 0) {
                idx += 4;
                block <<= 1;
            }
        }

        for (;;) {
            startidx = idx; /* track incomplete blocks */
            q = bin = ((Chunk *)((char *)&(D_0034c988[2 * (idx) + 2]) - 8));

            /* For each bin in this block */
            do {
                for (victim = ((bin)->bk); victim != bin; victim = victim->bk) {
                    victim_size = ((victim)->size & ~3);
                    remainder_size = ((victim_size) < (nb) ? -(long long)((nb) - (victim_size)) : (long long)((victim_size) - (nb)));

                    if (remainder_size >= 16) { /* split */
                        remainder = ((Chunk *)(((char *)(victim)) + (nb)));
                        ((victim)->size = (nb | 1));
                        bck = victim->bk;
fwd = victim->fd;
fwd->bk = bck;
bck->fd = fwd;
                        (((Chunk *)((char *)&(D_0034c988[2 * (1) + 2]) - 8)))->fd = (((Chunk *)((char *)&(D_0034c988[2 * (1) + 2]) - 8)))->bk = remainder;
remainder->fd = remainder->bk = (((Chunk *)((char *)&(D_0034c988[2 * (1) + 2]) - 8)));
                        ((remainder)->size = (remainder_size | 1));
                        (((Chunk *)((char *)(remainder) + (remainder_size)))->prev_size = (remainder_size));
                        __malloc_unlock(reent);
                        return ((void *)((char *)(victim) + 8));
                    } else if (remainder_size >= 0) { /* take */
                        (((Chunk *)(((char *)(victim)) + (victim_size)))->size |= 1);
                        bck = victim->bk;
fwd = victim->fd;
fwd->bk = bck;
bck->fd = fwd;
                        __malloc_unlock(reent);
                        return ((void *)((char *)(victim) + 8));
                    }
                }
                bin = ((Chunk *)((char *)(bin) + 8));
                if (idx < 63) {
                    bin = ((Chunk *)((char *)(bin) + 8));
                    ++idx;
                }
            } while ((++idx & (4 - 1)) != 0);

            /* Clear out the block bit, backtracking over a partial block */
            do {
                if ((startidx & (4 - 1)) == 0) {
                    (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->size) &= ~block;
                    break;
                }
                --startidx;
                q = ((Chunk *)((char *)(q) - 8));
            } while (((q)->fd) == q);

            /* Get to the next possibly nonempty block */
            if ((block <<= 1) <= (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->size) && (block != 0)) {
                while ((block & (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->size)) == 0) {
                    idx += 4;
                    block <<= 1;
                }
            } else {
                break;
            }
        }
    }

    /* Try to use the top chunk. There must be a remainder. */
    remainder_size = (((((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size & ~3)) < (nb) ? -(long long)((nb) - ((((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size & ~3))) : (long long)(((((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size & ~3)) - (nb)));
    if ((((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size & ~3) < nb || remainder_size < 16) {
        malloc_extend_top(reent, nb);
        remainder_size = (((((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size & ~3)) < (nb) ? -(long long)((nb) - ((((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size & ~3))) : (long long)(((((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size & ~3)) - (nb)));
        if ((((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size & ~3) < nb || remainder_size < 16) {
            __malloc_unlock(reent);
            return 0;
        }
    }

    victim = (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd);
    ((victim)->size = (nb | 1));
    (((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd) = ((Chunk *)(((char *)(victim)) + (nb)));
    (((((Chunk *)((char *)&(D_0034c988[2 * (0) + 2]) - 8))->fd))->size = (remainder_size | 1));
    __malloc_unlock(reent);
    return ((void *)((char *)(victim) + 8));
}

