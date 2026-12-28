/* Copy the first three aligned columns of a 4x4 transform, leaving
 * the translation to the caller. The first pair is stored before
 * reading the last column. Use identical or non-overlapping buffers. */
static inline void sh3_copy_basis(void *dst, const void *src)
{
    asm {
        lq t7, 0(src)
        lq t6, 16(src)
        sq t7, 0(dst)
        sq t6, 16(dst)
        lq t7, 32(src)
        sq t7, 32(dst)
    }
}
