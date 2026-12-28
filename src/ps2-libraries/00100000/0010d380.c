/* Allocate cleared memory. The zeroing follows the usual dlmalloc shape:
   short blocks are cleared word by word, longer ones by memset. */
typedef struct {
    unsigned prev_size, size;
} Chunk;

extern void *_malloc_r(void *, unsigned);
extern void *memset(void *, int, unsigned);

void *_calloc_r(void *arena, unsigned count, unsigned element)
{
    Chunk *p;
    unsigned csz;
    unsigned sz = count * element;
    void *mem = _malloc_r(arena, sz);

    if (mem == 0)
        return 0;
    p = (Chunk *)((char *)mem - 8);
    csz = p->size & ~3u;
    do {
        unsigned bytes = csz - sizeof(unsigned);
        if (bytes <= 9 * sizeof(unsigned)) {
            unsigned *z = (unsigned *)mem;
            if (bytes >= 5 * sizeof(unsigned)) {
                *z++ = 0;
                *z++ = 0;
                if (bytes >= 7 * sizeof(unsigned)) {
                    *z++ = 0;
                    *z++ = 0;
                    if (bytes >= 9 * sizeof(unsigned)) {
                        *z++ = 0;
                        *z++ = 0;
                    }
                }
            }
            *z++ = 0;
            *z++ = 0;
            *z = 0;
        } else {
            memset(mem, 0, bytes);
        }
    } while (0);
    return mem;
}
