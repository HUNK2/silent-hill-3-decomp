/* Invert an orthonormal affine transform by transposing the basis and
 * applying it to the negated translation. Matrices use four aligned
 * vectors. The fourth component of translation is preserved.
 */
static inline void sh3_rigid_inverse(void *dst, const void *src)
{
    asm {
        lq t0, 0(src)
        lq t1, 16(src)
        lq t2, 32(src)
        lqc2 vf4, 48(src)
        pextlw t3, t1, t0
        pextuw t4, t1, t0
        pextlw t5, zero, t2
        pextuw t6, zero, t2
        pcpyld t0, t5, t3
        pcpyud t1, t3, t5
        pcpyld t2, t6, t4
        qmtc2 t0, vf5
        qmtc2 t1, vf6
        qmtc2 t2, vf7
        vmulax.xyz ACC, vf5, vf4
        vmadday.xyz ACC, vf6, vf4
        vmaddz.xyz vf4, vf7, vf4
        sq t0, 0(dst)
        sq t1, 16(dst)
        vsub.xyz vf4, vf0, vf4
        sq t2, 32(dst)
        sqc2 vf4, 48(dst)
    }
}
