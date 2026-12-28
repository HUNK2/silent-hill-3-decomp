/* Right-handed XYZ cross product of aligned vectors. Clear W for a direction. */
static inline void sh3_cross3(void *dst, const void *a, const void *b)
{
    asm {
        lqc2 vf5, 0(a)
        lqc2 vf6, 0(b)
        vsub.w vf4, vf0, vf0
        vopmula.xyz ACC, vf5, vf6
        vopmsub.xyz vf4, vf6, vf5
        sqc2 vf4, 0(dst)
    }
}
