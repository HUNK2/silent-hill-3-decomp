/* Convert an aligned XYZ vector to fixed point in place, preserving
 * W verbatim. The two formats use four or twelve fractional bits. */
static inline void sh3_fixed_xyz4(void *v)
{
    asm {
        lqc2 vf4, 0(v)
        vftoi4.xyz vf4, vf4
        sqc2 vf4, 0(v)
    }
}

static inline void sh3_fixed_xyz12(void *v)
{
    asm {
        lqc2 vf4, 0(v)
        vftoi12.xyz vf4, vf4
        sqc2 vf4, 0(v)
    }
}
