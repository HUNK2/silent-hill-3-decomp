/* Multiply (x,y,z,1) by a column-major matrix. Ignore any W in the
 * source vector. Read all four aligned columns before storing. */
static inline void sh3_transform_point3(const void *matrix, const void *v, void *out)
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
        vmaddw.xyzw vf8, vf7, vf0
        sqc2 vf8, 0(out)
    }
}
