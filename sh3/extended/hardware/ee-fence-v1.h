/* Complete outstanding EE loads. No change to interrupt state. */
static inline void sh3_load_fence(void)
{
    asm {
        sync.l
    }
}
