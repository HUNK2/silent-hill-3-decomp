/* Source-first interface for a scale on aligned vectors. Keep the
 * input and result in the same VU register, allowing in-place use.
 * In the three-component form the input W passes through unchanged. */
static inline void sh3_scale_xyz(const void *src, void *dst, float factor)
{
    asm {
        mfc1 t7, factor
        lqc2 vf4, 0(src)
        qmtc2 t7, vf5
        vmulx.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_scale_xyzw(const void *src, void *dst, float factor)
{
    asm {
        mfc1 t7, factor
        lqc2 vf4, 0(src)
        qmtc2 t7, vf5
        vmulx.xyzw vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}
