/* Divide XYZ by a scalar via an EE single precision reciprocal
 * followed by a VU0 multiply. Preserve the input W component.
 * Both vectors are 16-byte aligned. In-place operation is supported. */
static inline void sh3_xyzscale_reciprocal(const void *src, void *dst, float divisor)
{
    asm {
        lui t7, 0x3f80
        mtc1 t7, f8
        div.s f8, f8, divisor
        lqc2 vf4, 0(src)
        mfc1 t7, f8
        qmtc2 t7, vf5
        vmulx.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

/* Componentwise scale, using a different factor on each axis. */
static inline void sh3_xyzscale_axes(const void *src, const void *scale, void *dst)
{
    asm {
        lqc2 vf4, 0(src)
        lqc2 vf5, 0(scale)
        vmul.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}
