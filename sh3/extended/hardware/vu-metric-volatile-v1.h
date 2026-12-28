/* The squared distance of vu-metric-v1.h as a volatile block. MWCC keeps
 * the whole block in place and does not schedule around it. */
static inline void sh3_metric_squared3_volatile(float *out, const void *a, const void *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf3, vf1, vf2
        vmul.xyz vf3, vf3, vf3
        vaddz.x vf3, vf3, vf3
        vaddy.x vf3, vf3, vf3
        qmfc2 t0, vf3
        mtc1 t0, f12
        sw t0, 0(out)
    }
}
