/* Blend aligned 16-byte blocks using eight signed halfword weights
 * for both halves. Saturate each product to a signed halfword before
 * shifting by seven, add the current sample, and clamp to 0..255.
 * The inputs are loaded before the output, so they may alias it. */
static inline void sh3_blend_bytes(void *out, const void *current, const void *previous, const short *weights)
{
    asm {
        lq t5, 0(weights)
        lq t0, 0(previous)
        pextlb t1, zero, t0
        lq t6, 0(current)
        pextlb t3, zero, t6
        psubh t1, t1, t3
        pmulth t1, t1, t5
        pextub t2, zero, t0
        pextub t4, zero, t6
        psubh t2, t2, t4
        pmfhl.sh t1
        pmulth t2, t2, t5
        psrah t1, t1, 7
        paddh t1, t1, t3
        pnor t6, zero, zero
        psrlh t6, t6, 8
        pmaxh t1, t1, zero
        pminh t1, t1, t6
        pmfhl.sh t2
        psrah t2, t2, 7
        paddh t2, t2, t4
        pmaxh t2, t2, zero
        pminh t2, t2, t6
        ppacb t2, t2, t1
        sq t2, 0(out)
    }
}
