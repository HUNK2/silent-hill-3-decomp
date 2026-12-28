/* The squared XYZ magnitude of vu-quantized-v1.h as a volatile block. The
 * sum moves to the FPU through v0. Vector storage must be 16-byte aligned. */
static inline float sh3_qvec_squared3_volatile(const void *vector)
{
    float length2;
    asm volatile {
        lqc2 vf4, 0(vector)
        vmove.xyzw vf5, vf4
        vmul.xyz vf5, vf4, vf5
        vaddy.x vf5, vf5, vf5
        vaddz.x vf5, vf5, vf5
        qmfc2 v0, vf5
        mtc1 v0, length2
    }
    return length2;
}
