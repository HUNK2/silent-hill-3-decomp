/* The load barrier of ee-fence-v1.h as a volatile block. */
static inline void sh3_load_fence_volatile(void)
{
    asm volatile {
        sync.l
    }
}
