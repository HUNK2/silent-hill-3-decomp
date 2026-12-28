/* Translate a four-component vector. All operands are aligned. Include
 * the displacement's W lane in the sum, and add displacement to base
 * in that order. */
static inline void sh3_offset4(const void *base, const void *displacement, void *dst)
{
    asm {
        lqc2 vf4, 0(displacement)
        lqc2 vf5, 0(base)
        vadd.xyzw vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}
