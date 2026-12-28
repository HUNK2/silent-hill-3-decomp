/* PS2 EE ordering primitives for the GNU toolchain. Keep memory
 * operations on their own side of the barrier. */
static __inline__ void sh3_ee_sync_loads(void)
{
    __asm__ volatile ("sync.l" : : : "memory");
}

static __inline__ void sh3_ee_sync_enable(void)
{
    __asm__ volatile ("sync.l\n\tei" : : : "memory");
}
