/* Field types and callback signatures are inferred from register use. */
extern void kernel_invalidate_dcache_lines(int, int);

void iInvalidDCache(int arg0, int arg1)
{
    kernel_invalidate_dcache_lines((arg0 & 0xffffffc0), (arg1 & 0xffffffc0));
}
