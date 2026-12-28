/* Convert signed fixed-point words to vector components with 15
 * fractional bits, and compute the squared XYZ magnitude of a vector.
 * Vector storage must be 16-byte aligned. */
static inline void sh3_qvec_decode15(const void *source, void *out)
{
    asm {
        lqc2 vf4, 0(source)
        vitof15.xyzw vf5, vf4
        sqc2 vf5, 0(out)
    }
}

static inline float sh3_qvec_squared3(const void *vector)
{
    int bits;
    float length2;
    asm {
        lqc2 vf4, 0(vector)
        vmove.xyzw vf5, vf4
        vmul.xyz vf5, vf4, vf5
        vaddy.x vf5, vf5, vf5
        vaddz.x vf5, vf5, vf5
        qmfc2 bits, vf5
        mtc1 bits, length2
    }
    return length2;
}

/* Quantize all four components in place by converting to signed
 * fixed point with four fractional bits and back to floats. */
static inline void sh3_qvec_quantize4(void *vector)
{
    asm {
        lqc2 vf4, 0(vector)
        vftoi4.xyzw vf5, vf4
        vitof4.xyzw vf4, vf5
        sqc2 vf4, 0(vector)
    }
}
