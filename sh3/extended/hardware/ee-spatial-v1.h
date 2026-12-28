/* Spatial vector operations with input parameters first. Aligned 16-byte
 * vectors carry XYZ and one homogeneous component.
 */
static inline void sh3_spatial_normalize3(const void *src, void *dst)
{
    asm {
        lqc2 vf4, 0(src)
        vmul.xyz vf5, vf4, vf4
        vaddy.x vf5, vf5, vf5
        vaddz.x vf5, vf5, vf5
        vrsqrt Q, vf0w, vf5x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        sqc2 vf4, 0(dst)
    }
}

/* XYZ = primary*weight + secondary*(1-weight). Keep primary.W. */
static inline void sh3_spatial_mix3(const void *primary, const void *secondary, float weight, void *dst)
{
    asm {
        mfc1 t7, weight
        qmtc2 t7, vf6
        vsubx.w vf6, vf0, vf6
        lqc2 vf4, 0(primary)
        lqc2 vf5, 0(secondary)
        vmulax.xyz ACC, vf4, vf6
        vmaddw.xyz vf4, vf5, vf6
        sqc2 vf4, 0(dst)
    }
}

/* Magnitude of the displacement from start to end, in that order. */
static inline float sh3_spatial_distance(const float *start, const float *end)
{
    float d;
    asm {
        lwc1 d, 0(end)
        lwc1 f8, 0(start)
        lwc1 f9, 4(end)
        sub.s d, d, f8
        lwc1 f10, 4(start)
        mula.s d, d
        lwc1 d, 8(end)
        lwc1 f8, 8(start)
        sub.s f9, f9, f10
        sub.s d, d, f8
        madda.s f9, f9
        madd.s d, d, d
        sqrt.s d, d
    }
    return d;
}
