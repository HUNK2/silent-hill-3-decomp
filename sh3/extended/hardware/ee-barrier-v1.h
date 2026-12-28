/* EE load completion barrier, followed by enabling interrupts. */
static inline void sh3_barrier_enable(void)
{
    asm {
        sync.l
        ei
    }
}
