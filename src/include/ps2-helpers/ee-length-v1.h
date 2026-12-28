/* The EE accumulator computes the magnitude of one vector. Memory holds
 * at least three single-precision components in XYZ order. */
static inline float sh3_length_xyz(const float *v)
{
    float length;
    asm {
        lwc1 length, 0(v)
        lwc1 f8, 4(v)
        lwc1 f9, 8(v)
        mula.s length, length
        madda.s f8, f8
        madd.s length, f9, f9
        sqrt.s length, length
    }
    return length;
}

/* Horizontal magnitude in the XZ plane. */
static inline float sh3_length_xz(const float *v)
{
    float length;
    asm {
        lwc1 length, 0(v)
        lwc1 f8, 8(v)
        mula.s length, length
        madd.s length, f8, f8
        sqrt.s length, length
    }
    return length;
}
