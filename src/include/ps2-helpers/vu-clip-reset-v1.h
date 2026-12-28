/* Reset the VU0 clip history before testing a new group of primitives.
 * Coprocessor 2 control register 18 holds the clip flags. */
static inline void sh3_reset_clip(void)
{
    asm {
        ctc2 zero, vi18
    }
}
