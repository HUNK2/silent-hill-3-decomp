/* Normalize an aligned XYZ direction (use_w = 0) or XYZW vector
 * (use_w = 1) using separate square-root and divide operations.
 * With XYZ alone, clear W. The two VU issue slots are the shared
 * Q-to-FMAC-to-divider schedule: VADDq writes the X lane used as
 * the divisor. VWAITQ protects the two asynchronous Q results. */
static inline void sh3_sqrt_normalize(void *dst, const void *src, int use_w)
{
    if (use_w) {
        asm {
            lqc2 vf4, 0(src)
            vmul.xyzw vf5, vf4, vf4
            vaddy.x vf5, vf5, vf5
            vaddz.x vf5, vf5, vf5
            vaddw.x vf5, vf5, vf5
        }
    } else {
        asm {
            lqc2 vf4, 0(src)
            vmul.xyz vf5, vf4, vf4
            vaddy.x vf5, vf5, vf5
            vaddz.x vf5, vf5, vf5
        }
    }
    asm {
        vsqrt Q, vf5x
        vwaitq
        vaddq.x vf5, vf0, Q
        vnop
        vnop
        vdiv Q, vf0w, vf5x
        vsub.xyzw vf6, vf0, vf0
        vwaitq
    }
    if (use_w) {
        asm {
            vmulq.xyzw vf6, vf4, Q
        }
    } else {
        asm {
            vmulq.xyz vf6, vf4, Q
        }
    }
    asm {
        sqc2 vf6, 0(dst)
    }
}
