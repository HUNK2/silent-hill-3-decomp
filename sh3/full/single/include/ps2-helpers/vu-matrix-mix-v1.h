/* Linear interpolation of all 16 matrix components. This does not
 * preserve orthogonality. All four columns of both inputs are read
 * before any output is stored. The three arrays are 16-byte aligned. */
static inline void sh3_matrix_mix(const void *from, const void *to, float t, void *out)
{
    asm {
        mfc1 t7, t
        qmtc2 t7, vf4
        vsubx.w vf4, vf0, vf4
        lqc2 vf6, 0(to)
        lqc2 vf5, 0(from)
        vmulax.xyzw ACC, vf6, vf4
        vmaddw.xyzw vf6, vf5, vf4
        lqc2 vf7, 16(to)
        lqc2 vf5, 16(from)
        vmulax.xyzw ACC, vf7, vf4
        vmaddw.xyzw vf7, vf5, vf4
        lqc2 vf8, 32(to)
        lqc2 vf5, 32(from)
        vmulax.xyzw ACC, vf8, vf4
        vmaddw.xyzw vf8, vf5, vf4
        lqc2 vf9, 48(to)
        lqc2 vf5, 48(from)
        vmulax.xyzw ACC, vf9, vf4
        vmaddw.xyzw vf9, vf5, vf4
        sqc2 vf6, 0(out)
        sqc2 vf7, 16(out)
        sqc2 vf8, 32(out)
        sqc2 vf9, 48(out)
    }
}
