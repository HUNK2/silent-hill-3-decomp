/* Copy a 4x4 matrix stored as four aligned 16-byte vectors.
 * The upper pair is transferred before the second pair is read.
 */
static inline void sh3_copy_matrix4(void *dst, const void *src)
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
