/* Source-first vector interfaces. All memory operands are 16-byte aligned.
 * Preserve the order of the operands, including for signed zeros.
 */
static inline void sh3_vec_sub(const void *a, const void *b, void *dst)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vsub.xyzw vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_vec_add(const void *a, const void *b, void *dst)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vadd.xyzw vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

/* Homogeneous displacement from start to end. */
static inline void sh3_vec_direction(const void *start, const void *end, void *dst)
{
    asm {
        lqc2 vf4, 0(end)
        lqc2 vf5, 0(start)
        vsub.xyzw vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_vec_abs4(const void *src, void *dst)
{
    asm {
        lqc2 vf4, 0(src)
        vabs.xyzw vf4, vf4
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_vec_to_int(const void *src, void *dst)
{
    asm {
        lqc2 vf4, 0(src)
        vftoi0.xyzw vf4, vf4
        sqc2 vf4, 0(dst)
    }
}

/* Linearly interpolate all four lanes, including W. */
static inline void sh3_vec_lerp4(const void *from, const void *to, float t, void *dst)
{
    asm {
        lqc2 vf4, 0(to)
        lqc2 vf5, 0(from)
        mfc1 t0, t
        qmtc2 t0, vf6
        vaddw.x vf7, vf0, vf0
        vsub.x vf8, vf7, vf6
        vmulax.xyzw ACC, vf4, vf6
        vmaddx.xyzw vf9, vf5, vf8
        sqc2 vf9, 0(dst)
    }
}
