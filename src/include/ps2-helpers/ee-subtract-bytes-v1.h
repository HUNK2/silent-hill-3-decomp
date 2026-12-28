/* Saturating unsigned component subtraction on one aligned 16-byte
 * block. Expand bytes to signed halfwords before taking differences,
 * clip to 0..255, then pack. Both inputs may overlap the result. */
static inline void sh3_subtract_bytes(void *out, const void *a, const void *b)
{
    asm {
        lq t0, 0(a)
        lq t3, 0(b)
        pextlb t1, zero, t0
        pextub t2, zero, t0
        pextub t4, zero, t3
        pextlb t3, zero, t3
        psubh t1, t1, t3
        psubh t2, t2, t4
        pnor t4, zero, zero
        psrlh t4, t4, 8
        pmaxh t1, t1, zero
        pminh t1, t1, t4
        pmaxh t2, t2, zero
        pminh t2, t2, t4
        ppacb t2, t2, t1
        sq t2, 0(out)
    }
}
