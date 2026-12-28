/* One aligned 16-byte transfer on the R5900. Both pointers must be aligned.
 * t7 is the scratch register. The surrounding code and delay slots are
 * scheduled by the PS2 compiler.
 */
static inline void sh3_copy_quad(void *dst, const void *src)
{
    asm {
        lq t7, 0(src)
        sq t7, 0(dst)
    }
}
