/* Compute the aligned displacement end - start in XYZ and retain end.W. */
static inline void sh3_displacement3(void *dst, const void *start, const void *end)
{
    asm {
        lqc2 vf4, 0(end)
        lqc2 vf5, 0(start)
        vsub.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}
