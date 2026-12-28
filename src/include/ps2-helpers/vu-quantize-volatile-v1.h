/* The in-place four-part quantization of vu-quantized-v1.h as a volatile
 * block. Vector storage must be 16-byte aligned. */
static inline void sh3_qvec_quantize4_volatile(void *vector)
{
    asm volatile {
        lqc2 vf4, 0(vector)
        vftoi4.xyzw vf5, vf4
        vitof4.xyzw vf4, vf5
        sqc2 vf4, 0(vector)
    }
}
