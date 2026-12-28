/* Write 16-byte aligned row pairs in source-first order. Each pair is
 * completely loaded before either destination row is overwritten.
 */
static inline void sh3_store_pair(const void *src, void *dst)
{
    asm {
        lq t6, 0(src)
        lq t7, 16(src)
        sq t6, 0(dst)
        sq t7, 16(dst)
    }
}

static inline void sh3_store_matrix4(const void *src, void *dst)
{
    asm {
        lq t6, 0(src)
        lq t7, 16(src)
        sq t6, 0(dst)
        sq t7, 16(dst)
        lq t6, 32(src)
        lq t7, 48(src)
        sq t6, 32(dst)
        sq t7, 48(dst)
    }
}
