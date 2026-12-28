/* All four lanes are blended, including W. Both inputs and the output
 * point to aligned vectors. Weight is the coefficient of to. */
static inline void sh3_interpolate4(void *dst, const void *from, const void *to, float weight)
{
    asm {
        mfc1 t7, weight
        qmtc2 t7, vf6
        vsubx.w vf6, vf0, vf6
        lqc2 vf4, 0(to)
        lqc2 vf5, 0(from)
        vmulax.xyzw ACC, vf4, vf6
        vmaddw.xyzw vf4, vf5, vf6
        sqc2 vf4, 0(dst)
    }
}
