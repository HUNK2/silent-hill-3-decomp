/* Aligned source-first subtraction of XYZ vectors. W comes from the
 * minuend. Output may alias either input. */
static inline void sh3_relative3(const void *a, const void *b, void *dst)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vsub.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}
