/* Dot products of aligned vectors. The reduction accumulates the
 * product in the X lane, in component order. */
static inline float sh3_dot3(const void *a, const void *b)
{
    int bits;
    float result;
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vmul.xyz vf5, vf4, vf5
        vaddy.x vf5, vf5, vf5
        vaddz.x vf5, vf5, vf5
        qmfc2 bits, vf5
        mtc1 bits, result
    }
    return result;
}

static inline float sh3_dot4(const void *a, const void *b)
{
    int bits;
    float result;
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vmul.xyzw vf5, vf4, vf5
        vaddy.x vf5, vf5, vf5
        vaddz.x vf5, vf5, vf5
        vaddw.x vf5, vf5, vf5
        qmfc2 bits, vf5
        mtc1 bits, result
    }
    return result;
}
