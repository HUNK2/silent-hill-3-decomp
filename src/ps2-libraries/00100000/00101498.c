/* The two unsigned words hold inclusive cache-range addresses. */
extern int DIntr(void);
extern void EIntr(void);
extern void kernel_invalidate_dcache_lines(unsigned, unsigned);

void InvalidDCache(unsigned start, unsigned end)
{
    unsigned enabled = sh3_status_read();
    enabled &= 0x10000u;
    if (enabled)
        DIntr();

    kernel_invalidate_dcache_lines(start & ~63u, end & ~63u);
    if (enabled)
        EIntr();
}
