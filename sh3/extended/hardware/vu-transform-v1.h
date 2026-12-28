/* Matrix applied to an XYZW column vector. Read the entire input
 * vector and the four aligned matrix columns before storing the result. */
static inline void sh3_transform_vector(const void *v, const void *matrix, void *dst)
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
