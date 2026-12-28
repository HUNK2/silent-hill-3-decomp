/* Dual-prime motion vector derivation, as in the MPEG-2 reference decoder's
 * Dual_Prime_Arithmetic. The halving rounds away from zero for positive vectors. */
typedef struct {
    unsigned char reserved[0x174];
    int picture_structure;
    int top_field_first;
} State;

static __inline__ int halve(int value, int sign, int offset, int bias)
{
    return (sign > 0 ? (value + 1) >> 1 : value >> 1) + offset + bias;
}

void mpeg_dual_prime_vectors(State *state, int DMV[][2], const int *dmvector, int mvx, int mvy)
{
    if (state->picture_structure == 3) {
        if (state->top_field_first) {
            DMV[0][0] = halve(mvx, mvx, dmvector[0], 0);
            DMV[0][1] = halve(mvy, mvy, dmvector[1], -1);
            DMV[1][0] = halve(3 * mvx, mvx, dmvector[0], 0);
            DMV[1][1] = halve(3 * mvy, mvy, dmvector[1], 1);
        } else {
            DMV[0][0] = halve(3 * mvx, mvx, dmvector[0], 0);
            DMV[0][1] = halve(3 * mvy, mvy, dmvector[1], -1);
            DMV[1][0] = halve(mvx, mvx, dmvector[0], 0);
            DMV[1][1] = halve(mvy, mvy, dmvector[1], 1);
        }
    } else {
        DMV[0][0] = halve(mvx, mvx, dmvector[0], 0);
        DMV[0][1] = halve(mvy, mvy, dmvector[1], 0);
        if (state->picture_structure == 1)
            DMV[0][1]--;
        else
            DMV[0][1]++;
    }
}
