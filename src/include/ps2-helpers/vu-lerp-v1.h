/* Input-first XYZ interpolation. At t=0 the result has the XYZ of
 * from, at t=1 the XYZ of to. W always comes from to. The aligned
 * output may alias either input since both loads precede the store.
 */
static inline void sh3_lerp3(const void *from, const void *to, float t, void *dst)
{
    asm {
        mfc1 t7, t
        qmtc2 t7, vf6
        vsubx.w vf6, vf0, vf6
        lqc2 vf4, 0(to)
        lqc2 vf5, 0(from)
        vmulax.xyz ACC, vf4, vf6
        vmaddw.xyz vf4, vf5, vf6
        sqc2 vf4, 0(dst)
    }
}
