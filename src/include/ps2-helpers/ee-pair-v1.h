/* One aligned 32-byte transfer. Both 16-byte units are loaded before
 * either store. Use 16-byte aligned pointers and the EE register pair.
 */
static inline void sh3_copy_pair(void *dst, const void *src)
{
    asm {
        lq t6, 0(src)
        lq t7, 16(src)
        sq t6, 0(dst)
        sq t7, 16(dst)
    }
}
