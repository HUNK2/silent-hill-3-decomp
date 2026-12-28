/* newlib mallocr.c: _malloc_trim_r. 0034c988 is av_, whose third word is top. */
typedef struct {
    unsigned int previous;
    unsigned int size;
} Chunk;

/* current_mallinfo. Its first field counts the memory obtained from sbrk. */
typedef struct {
    int arena;
    int rest[9];
} MallocInfo;

extern Chunk *D_0034c988[];
extern char *D_0034cda0;
extern MallocInfo D_0034cdb8;
extern void __malloc_lock(void *);
extern void __malloc_unlock(void *);
extern void *_sbrk_r(void *, int);

int _malloc_trim_r(void *reent, unsigned int pad)
{
    long long top_size;
    long long extra;
    char *current_brk;
    char *new_brk;
    unsigned long long pagesz = 4096;

    __malloc_lock(reent);
    top_size = D_0034c988[2]->size & ~3;
    extra = ((top_size - pad - 16 + (pagesz - 1)) / pagesz - 1) * pagesz;

    if (extra < (long long)pagesz) {
        __malloc_unlock(reent);
        return 0;
    } else {
        current_brk = (char *)_sbrk_r(reent, 0);
        if (current_brk != (char *)D_0034c988[2] + top_size) {
            __malloc_unlock(reent);
            return 0;
        } else {
            new_brk = (char *)_sbrk_r(reent, -extra);
            if (new_brk == (char *)-1) {
                current_brk = (char *)_sbrk_r(reent, 0);
                top_size = current_brk - (char *)D_0034c988[2];
                if (top_size >= 16) {
                    D_0034cdb8.arena = current_brk - D_0034cda0;
                    D_0034c988[2]->size = top_size | 1;
                }
                __malloc_unlock(reent);
                return 0;
            } else {
                D_0034c988[2]->size = (top_size - extra) | 1;
                D_0034cdb8.arena -= extra;
                __malloc_unlock(reent);
                return 1;
            }
        }
    }
}
