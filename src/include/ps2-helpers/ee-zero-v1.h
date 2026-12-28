/* Clear the full aligned quadword with the EE zero register. */
static inline void sh3_zero_quad(void *dst)
{
    asm {
        sq zero, 0(dst)
    }
}
