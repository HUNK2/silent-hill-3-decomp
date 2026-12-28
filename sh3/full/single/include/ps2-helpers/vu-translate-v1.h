/* Copy a 4x4 matrix and add an XYZ offset to its fourth column. The W of
 * that column is kept. All storage must be 16-byte aligned. The destination
 * may be the source matrix. */
static inline void sh3_translate_matrix4(void *dst, const void *matrix, const void *offset)
{
    asm {
        lqc2 vf5, 0(offset)
        lqc2 vf4, 48(matrix)
        lq t7, 0(matrix)
        lq t6, 16(matrix)
        sq t7, 0(dst)
        vadd.xyz vf4, vf4, vf5
        sq t6, 16(dst)
        lq t7, 32(matrix)
        sq t7, 32(dst)
        sqc2 vf4, 48(dst)
    }
}
