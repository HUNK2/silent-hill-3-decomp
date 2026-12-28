/* Linear combination of two aligned XYZW vectors with independent
 * coefficients. Rounding is provided by the VU0 accumulator. */
static inline void sh3_weighted_pair4(const void *a, const void *b, float wa, float wb, void *out)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        mfc1 t0, wa
        qmtc2 t0, vf6
        mfc1 t0, wb
        qmtc2 t0, vf7
        vmulax.xyzw ACC, vf4, vf6
        vmaddx.xyzw vf12, vf5, vf7
        sqc2 vf12, 0(out)
    }
}
