/* The load barrier and interrupt enable of ee-barrier-v1.h as a
 * volatile block. */
static inline void sh3_barrier_enable_volatile(void)
{
    asm volatile {
        sync.l
        ei
    }
}
