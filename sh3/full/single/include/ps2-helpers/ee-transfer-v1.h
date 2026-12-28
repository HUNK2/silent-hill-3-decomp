/* Source-first interface for aligned 16-byte transfers. The two-output
 * version takes one snapshot before updating either destination.
 */
static inline void sh3_transfer_quad(const void *src, void *dst)
{
    asm {
        lq t7, 0(src)
        sq t7, 0(dst)
    }
}

static inline void sh3_transfer_both(const void *src, void *first, void *second)
{
    asm {
        lq t7, 0(src)
        sq t7, 0(first)
        sq t7, 0(second)
    }
}
