/* The R5900 uses bit zero of the index to select a data-cache way.
 * Index operations take a byte index including the way. Hit operations
 * use an address. The caller supplies the range, alignment and policy. */
static __inline__ unsigned sh3_cache_tag(unsigned index)
{
    unsigned tag;
    __asm__ volatile ("sync.l\n\tcache 0x10,%1\n\tsync.l\n\tmfc0 %0,$28"
                      : "=r" (tag) : "m" (*(const unsigned char *)index) : "memory");
    return tag;
}

static __inline__ void sh3_cache_writeback_invalidate(unsigned index)
{
    __asm__ volatile ("sync.l\n\tcache 0x14,%0\n\tsync.l"
                      : : "m" (*(const unsigned char *)index) : "memory");
}

static __inline__ void sh3_cache_invalidate(unsigned index)
{
    __asm__ volatile ("sync.l\n\tcache 0x16,%0\n\tsync.l"
                      : : "m" (*(const unsigned char *)index) : "memory");
}

/* Separate hit operations on adjacent lines with sh3_ee_sync_loads().
 * Also issue the barrier before the first and after the last line. */
static __inline__ void sh3_cache_flush_line(const void *p)
{
    __asm__ volatile ("cache 0x18,%0" : : "m" (*(const unsigned char *)p) : "memory");
}
