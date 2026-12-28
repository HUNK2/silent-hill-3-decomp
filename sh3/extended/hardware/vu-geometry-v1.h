/* VU0 vector operations. Vector operands and matrix rows are 16-byte
 * aligned. A memory scale points at a single 32-bit float.
 */
static inline void sh3_geo_point(void *dst, const void *v)
{
    asm {
        lqc2 vf4, 0(v)
        vmove.w vf4, vf0
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_geo_square4(void *dst, const void *v)
{
    asm {
        lqc2 vf4, 0(v)
        vmove.xyzw vf5, vf4
        vmul.xyzw vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_geo_transform_basis(void *dst, const void *matrix, const void *v)
{
    asm {
        lqc2 vf4, 0(v)
        lqc2 vf5, 0(matrix)
        lqc2 vf6, 16(matrix)
        vmulax.xyzw ACC, vf5, vf4
        lqc2 vf5, 32(matrix)
        vmadday.xyzw ACC, vf6, vf4
        vmaddaz.xyzw ACC, vf5, vf4
        vmaddw.xyzw vf4, vf0, vf4
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_geo_transform_rows(void *dst, const void *matrix, const void *v)
{
    asm {
        lqc2 vf4, 0(matrix)
        lqc2 vf5, 16(matrix)
        lqc2 vf6, 32(matrix)
        lqc2 vf7, 48(matrix)
        lqc2 vf8, 0(v)
        vmulax.xyzw ACC, vf4, vf8
        vmadday.xyzw ACC, vf5, vf8
        vmaddaz.xyzw ACC, vf6, vf8
        vmaddw.xyzw vf9, vf7, vf8
        sqc2 vf9, 0(dst)
    }
}

static inline void sh3_geo_scale4_mem(void *dst, const void *v, const float *factor)
{
    asm {
        lw t7, 0(factor)
        lqc2 vf4, 0(v)
        qmtc2 t7, vf5
        vmulx.xyzw vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_geo_scale3_mem(void *dst, const void *v, const float *factor)
{
    asm {
        lw t7, 0(factor)
        lqc2 vf4, 0(v)
        qmtc2 t7, vf5
        vmulx.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}

static inline void sh3_geo_scale4(void *dst, const void *v, float factor)
{
    asm {
        lqc2 vf4, 0(v)
        mfc1 t0, factor
        qmtc2 t0, vf5
        vmulx.xyzw vf6, vf4, vf5
        sqc2 vf6, 0(dst)
    }
}

static inline void sh3_geo_scale3(void *dst, const void *v, float factor)
{
    asm {
        lqc2 vf4, 0(v)
        mfc1 t0, factor
        qmtc2 t0, vf5
        vmulx.xyz vf4, vf4, vf5
        sqc2 vf4, 0(dst)
    }
}
