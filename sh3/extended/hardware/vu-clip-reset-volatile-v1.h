/* The VU0 clip history reset of vu-clip-reset-v1.h as a volatile block. */
static inline void sh3_reset_clip_volatile(void)
{
    asm volatile {
        ctc2 zero, vi18
    }
}
