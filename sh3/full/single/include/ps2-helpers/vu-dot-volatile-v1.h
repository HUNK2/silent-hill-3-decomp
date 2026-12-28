/* The four-part dot product of vu-dot-v1.h as a volatile block. The sum
 * moves to the FPU through v0. Vector storage must be 16-byte aligned. */
static inline float sh3_dot4_volatile(const void *a, const void *b)
{
    float result;
    asm volatile {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vmul.xyzw vf5, vf4, vf5
        vaddy.x vf5, vf5, vf5
        vaddz.x vf5, vf5, vf5
        vaddw.x vf5, vf5, vf5
        qmfc2 v0, vf5
        mtc1 v0, result
    }
    return result;
}
