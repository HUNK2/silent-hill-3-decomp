/* Squared distance of two aligned vectors, ignoring W. The VU combines
 * X and Z first, then Y. The scalar result is mirrored in f12 and memory.
 */
static inline void sh3_metric_squared3(float *out, const void *a, const void *b)
{
    asm {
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
