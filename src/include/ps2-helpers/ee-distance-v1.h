/* Euclidean length of a difference in xyz. Each input holds at least
 * three floats. The EE accumulator rounds the component sum in hardware.
 */
static inline float sh3_distance3(const float *a, const float *b)
{
    float d;
    asm {
        lwc1 d, 0(a)
        lwc1 f8, 0(b)
        lwc1 f9, 4(a)
        sub.s d, d, f8
        lwc1 f10, 4(b)
        mula.s d, d
        lwc1 d, 8(a)
        lwc1 f8, 8(b)
        sub.s f9, f9, f10
        sub.s d, d, f8
        madda.s f9, f9
        madd.s d, d, d
        sqrt.s d, d
    }
    return d;
}
