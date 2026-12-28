/* Copy one to four aligned 128-bit packet rows, destination first. Every
 * row is loaded before the first store, so the ranges may overlap. The rows
 * travel in the R5900 argument registers a2, a3, t0 and t1, the same ones
 * the GNU operation sh3_aligned_matrix uses. Both pointers must be aligned.
 */
static inline void sh3_packet_copy1(void *dst, const void *src)
{
    asm {
        lq a2, 0(src)
        sq a2, 0(dst)
    }
}

static inline void sh3_packet_copy2(void *dst, const void *src)
{
    asm {
        lq a2, 0(src)
        lq a3, 16(src)
        sq a2, 0(dst)
        sq a3, 16(dst)
    }
}

static inline void sh3_packet_copy3(void *dst, const void *src)
{
    asm {
        lq a2, 0(src)
        lq a3, 16(src)
        lq t0, 32(src)
        sq a2, 0(dst)
        sq a3, 16(dst)
        sq t0, 32(dst)
    }
}

static inline void sh3_packet_copy4(void *dst, const void *src)
{
    asm {
        lq a2, 0(src)
        lq a3, 16(src)
        lq t0, 32(src)
        lq t1, 48(src)
        sq a2, 0(dst)
        sq a3, 16(dst)
        sq t0, 32(dst)
        sq t1, 48(dst)
    }
}
