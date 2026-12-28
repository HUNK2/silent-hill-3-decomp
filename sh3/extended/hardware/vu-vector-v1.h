/* VU0 four-component operations. Each vector and matrix row is 16-byte
 * aligned. The W lane is preserved by the operations on xyz only.
 */
static inline void sh3_vu_origin(void *dst)
{
    asm {
        sqc2 vf0, 0(dst)
    }
}

static inline void sh3_vu_add4(void *dst, const void *a, const void *b)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vadd.xyzw vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_vu_sub4(void *dst, const void *a, const void *b)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vsub.xyzw vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_vu_scale4(void *dst, const void *a, float scalar)
{
    asm {
        mfc1 t7, scalar
        lqc2 vf4, 0(a)
        qmtc2 t7, vf5
        vmulx.xyzw vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_vu_scale3(void *dst, const void *a, float scalar)
{
    asm {
        mfc1 t7, scalar
        lqc2 vf4, 0(a)
        qmtc2 t7, vf5
        vmulx.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_vu_normalize3(void *dst, const void *v)
{
    asm {
        lqc2 vf4, 0(v)
        vmul.xyz vf5, vf4, vf4
        vaddy.x vf5, vf5, vf5
        vaddz.x vf5, vf5, vf5
        vrsqrt Q, vf0w, vf5x
        vwaitq
        vmulq.xyz vf4, vf4, Q
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_vu_transform4(void *dst, const void *matrix, const void *v)
{
    asm {
        lqc2 vf4, 0(v)
        lqc2 vf5, 0(matrix)
        lqc2 vf6, 16(matrix)
        vmulax.xyzw ACC, vf5, vf4
        lqc2 vf5, 32(matrix)
        vmadday.xyzw ACC, vf6, vf4
        lqc2 vf6, 48(matrix)
        vmaddaz.xyzw ACC, vf5, vf4
        vmaddw.xyzw vf4, vf6, vf4
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_vu_identity4(void *matrix)
{
    asm {
        vsub.xyzw vf5, vf0, vf0
        vsub.xyzw vf6, vf0, vf0
        vmr32.xyzw vf4, vf0
        vaddw.y vf5, vf0, vf0
        vaddw.x vf6, vf0, vf0
        sqc2 vf0, 48(matrix)
        sqc2 vf4, 32(matrix)
        sqc2 vf5, 16(matrix)
        sqc2 vf6, 0(matrix)
    }
}

/* Conversions use four signed words. "fixed4" has four fractional bits.
 * Use the independent output register when the VU sources must remain live.
 */
static inline void sh3_vu_from_fixed4(void *dst, const void *src)
{
    asm {
        lqc2 vf4, 0(src)
        vitof4.xyzw vf5, vf4
        sqc2 vf5, 0(dst)
    }
}

static inline void sh3_vu_to_fixed4(void *dst, const void *src)
{
    asm {
        lqc2 vf4, 0(src)
        vftoi4.xyzw vf5, vf4
        sqc2 vf5, 0(dst)
    }
}

static inline void sh3_vu_from_int(void *dst, const void *src)
{
    asm {
        lqc2 vf4, 0(src)
        vitof0.xyzw vf5, vf4
        sqc2 vf5, 0(dst)
    }
}

static inline void sh3_vu_to_int(void *dst, const void *src)
{
    asm {
        lqc2 vf4, 0(src)
        vftoi0.xyzw vf5, vf4
        sqc2 vf5, 0(dst)
    }
}

static inline void sh3_vu_sum4(void *dst, const void *a, const void *b)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vadd.xyzw vf6, vf4, vf5
        sqc2 vf6, 0(dst)
    }
}

static inline void sh3_vu_difference4(void *dst, const void *a, const void *b)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vsub.xyzw vf6, vf4, vf5
        sqc2 vf6, 0(dst)
    }
}

static inline void sh3_vu_product4(void *dst, const void *a, const void *b)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vmul.xyzw vf6, vf4, vf5
        sqc2 vf6, 0(dst)
    }
}

static inline void sh3_vu_cross3(void *dst, const void *a, const void *b)
{
    asm {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vopmula.xyz ACC, vf4, vf5
        vopmsub.xyz vf6, vf5, vf4
        vsub.w vf6, vf6, vf6
        sqc2 vf6, 0(dst)
    }
}
