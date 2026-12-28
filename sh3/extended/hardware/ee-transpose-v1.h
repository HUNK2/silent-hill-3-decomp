/* Four 16-byte rows of 32-bit elements. Interleave the word pairs,
 * then combine corresponding doublewords to produce columns. Both
 * forms load all inputs before the first store and support aliasing.
 */
static inline void sh3_transpose4(void *dst, const void *src)
{
    asm {
        lq t0, 0(src)
        lq t1, 16(src)
        lq t2, 32(src)
        lq t3, 48(src)
        pextlw t4, t1, t0
        pextuw t5, t1, t0
        pextlw t6, t3, t2
        pextuw t7, t3, t2
        pcpyld t0, t6, t4
        pcpyud t1, t4, t6
        pcpyld t2, t7, t5
        pcpyud t3, t5, t7
        sq t0, 0(dst)
        sq t1, 16(dst)
        sq t2, 32(dst)
        sq t3, 48(dst)
    }
}

/* The implicit fourth input row is the homogeneous origin (0,0,0,1). */
static inline void sh3_transpose_basis(void *dst, const void *src)
{
    asm {
        lq t0, 0(src)
        lq t1, 16(src)
        lq t2, 32(src)
        qmfc2 t3, vf0
        pextlw t4, t1, t0
        pextuw t5, t1, t0
        pextlw t6, t3, t2
        pextuw t7, t3, t2
        pcpyld t0, t6, t4
        pcpyud t1, t4, t6
        pcpyld t2, t7, t5
        pcpyud t3, t5, t7
        sq t0, 0(dst)
        sq t1, 16(dst)
        sq t2, 32(dst)
        sq t3, 48(dst)
    }
}
