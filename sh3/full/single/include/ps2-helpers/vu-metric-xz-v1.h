/* Horizontal distance squared on VU0 for two aligned XYZ vectors.
 * The result is returned through memory and mirrored in f12. */
static inline void sh3_metric_squared_xz(float *out, const void *a, const void *b)
{
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xz vf3, vf1, vf2
        vmul.xz vf3, vf3, vf3
        vaddz.x vf3, vf3, vf3
        qmfc2 t0, vf3
        mtc1 t0, f12
        sw t0, 0(out)
    }
}
