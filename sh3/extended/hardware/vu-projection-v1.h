/* Project a homogeneous point using a column-major matrix. The EE
 * vector unit divides XYZ by clip W. Store XYW with four fractional
 * bits and integer Z. Also return the packed XY and depth for the GS.
 * Point, matrix and output are all 16-byte aligned. */
static inline unsigned long long sh3_project_vertex(const void *point, const void *matrix, void *out)
{
    unsigned long long packed;
    asm {
        lqc2 vf4, 0(point)
        lqc2 vf5, 0(matrix)
        lqc2 vf6, 16(matrix)
        vmulax.xyzw ACC, vf5, vf4
        vmadday.xyzw ACC, vf6, vf4
        lqc2 vf5, 32(matrix)
        lqc2 vf6, 48(matrix)
        vmaddaz.xyzw ACC, vf5, vf4
        vmaddw.xyzw vf4, vf6, vf4
        vdiv Q, vf0w, vf4w
        vwaitq
        vmulq.xyz vf4, vf4, Q
        vftoi4.xyw vf4, vf4
        vftoi0.z vf4, vf4
        sqc2 vf4, 0(out)
        qmfc2 packed, vf4
        pexch t7, packed
        pextuw packed, zero, packed
        pextlw packed, packed, t7
    }
    return packed;
}
