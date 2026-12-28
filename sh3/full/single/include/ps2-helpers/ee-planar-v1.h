/* Euclidean distance in a plane. Each point contains consecutive X and Y
 * components. Keep the two-term sum in the EE floating-point accumulator. */
static inline float sh3_planar_distance_xy(const float *a, const float *b)
{
    float d;
    asm {
        lwc1 d, 0(a)
        lwc1 f8, 0(b)
        lwc1 f9, 4(a)
        lwc1 f10, 4(b)
        sub.s d, d, f8
        sub.s f9, f9, f10
        mula.s d, d
        madd.s d, f9, f9
        sqrt.s d, d
    }
    return d;
}
