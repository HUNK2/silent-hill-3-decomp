/* XYZ displacement from start to end, source first. Both inputs and the
 * output are 16-byte aligned. The output keeps the W component of end.
 */
static inline void sh3_direction3(const void *start, const void *end, void *dst)
{
    asm {
        lqc2 vf4, 0(end)
        lqc2 vf5, 0(start)
        vsub.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}
