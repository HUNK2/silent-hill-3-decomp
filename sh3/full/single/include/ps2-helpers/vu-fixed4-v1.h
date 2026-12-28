/* Scalar conversion between single precision and signed fixed point
 * with four fractional bits. Both operations use the X lane of VU0.
 * Raw bits are for packed data containing a single IEEE float word. */
static inline float sh3_fixed4_to_float(int fixed)
{
    float result;
    asm {
        qmtc2 fixed, vf4
        vitof4.x vf4, vf4
        qmfc2 t7, vf4
        mtc1 t7, result
    }
    return result;
}

static inline int sh3_fixed4_from_bits(unsigned bits)
{
    asm {
        qmtc2 bits, vf4
        vftoi4.x vf4, vf4
        qmfc2 bits, vf4
    }
    return (int)bits;
}

static inline int sh3_fixed4_from_float(float value)
{
    int result;
    asm {
        mfc1 result, value
        qmtc2 result, vf4
        vftoi4.x vf4, vf4
        qmfc2 result, vf4
    }
    return result;
}
