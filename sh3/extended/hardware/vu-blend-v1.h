/* Interpolate XYZ. Load "to" into vf4 and retain its W component.
 * The W lane of vf6 supplies the complementary weight.
 */
static inline void sh3_blend3(void *dst, const void *from, const void *to, float weight)
{
    asm {
        mfc1 t7, weight
        qmtc2 t7, vf6
        vsubx.w vf6, vf0, vf6
        lqc2 vf4, 0(to)
        lqc2 vf5, 0(from)
        vmulax.xyz ACC, vf4, vf6
        vmaddw.xyz vf4, vf5, vf6
        sqc2 vf4, 0(dst)
    }
}
