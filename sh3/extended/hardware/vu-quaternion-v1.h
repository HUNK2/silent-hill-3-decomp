/* Convert an aligned unit XYZW quaternion into rotation columns.
 * Pass a constant nonzero full_matrix for a 4x4 matrix with identity
 * translation. Otherwise only the three axis columns are written. */
static inline void sh3_quat_rotation(void *out, const void *q, int full_matrix)
{
    if (full_matrix) {
        asm {
            lqc2 vf4, 0(q)
            vsub.xyzw vf8, vf0, vf0
            vadd.w vf8, vf8, vf0
            vmr32.xyzw vf7, vf8
            vmr32.xyzw vf6, vf7
            vmr32.xyzw vf5, vf6
        }
    } else {
        asm {
            lqc2 vf4, 0(q)
            vmr32.xyzw vf7, vf0
            vsub.xyzw vf6, vf0, vf0
            vaddw.y vf6, vf0, vf0
            vsub.xyzw vf5, vf0, vf0
            vaddw.x vf5, vf0, vf0
        }
    }
    asm {
        vadd.xyzw vf10, vf4, vf4
        vmul.xyz vf11, vf10, vf4
        vopmula.xyz ACC, vf10, vf4
        vmaddw.xyz vf12, vf10, vf4
        vmsubw.xyz vf13, vf10, vf4
        vsuby.x vf5, vf5, vf11
        vaddz.y vf5, vf5, vf12
        vaddy.z vf5, vf5, vf13
        vsubz.x vf5, vf5, vf11
        vsubx.y vf6, vf6, vf11
        vaddz.x vf6, vf6, vf13
        vaddx.z vf6, vf6, vf12
        vsubz.y vf6, vf6, vf11
        vsubx.z vf7, vf7, vf11
        vaddy.x vf7, vf7, vf12
        vaddx.y vf7, vf7, vf13
        vsuby.z vf7, vf7, vf11
        sqc2 vf5, 0(out)
        sqc2 vf6, 16(out)
        sqc2 vf7, 32(out)
    }
    if (full_matrix) {
        asm {
            sqc2 vf8, 48(out)
        }
    }
}
