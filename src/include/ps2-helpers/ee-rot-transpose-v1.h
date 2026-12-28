/* Transpose the upper 3x3 basis of a 4x4 matrix without converting
 * any elements. Preserve row 3, column 3 and all diagonal entries.
 * Matrices must be 16-byte aligned and either identical or disjoint. */
static inline void sh3_rot_transpose(const void *src, void *out)
{
    asm {
        lq t0, 0(src)
        lq t1, 16(src)
        lq t2, 32(src)
        lq t3, 48(src)
        sq t0, 0(out)
        sq t1, 16(out)
        sq t2, 32(out)
        sq t3, 48(out)

        lw t0, 16(src)
        lw t1, 32(src)
        lw t2, 4(src)
        lw t3, 8(src)
        sw t0, 4(out)
        sw t1, 8(out)
        sw t2, 16(out)
        sw t3, 32(out)

        lw t0, 36(src)
        lw t1, 24(src)
        sw t0, 24(out)
        sw t1, 36(out)
    }
}
