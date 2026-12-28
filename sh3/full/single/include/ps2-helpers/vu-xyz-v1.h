/* Aligned vector arithmetic on XYZ. Each output inherits W from the
 * first vector loaded. All sources are read before the store. */
static inline void sh3_xyz_sub(void *dst, const void *a, const void *b)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vsub.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_xyz_add(void *dst, const void *a, const void *b)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vadd.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

/* Evaluate scale * v + base with separate multiplication and addition. */
static inline void sh3_xyz_scale_add(void *dst, const void *v, const void *base, float scale)
{
    asm {
        lqc2 vf4, 0(v)
        lqc2 vf5, 0(base)
        mfc1 t7, scale
        qmtc2 t7, vf6
        vmulx.xyz vf4, vf4, vf6
        vadd.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}
