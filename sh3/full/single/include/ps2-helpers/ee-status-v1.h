/* Read the raw R5900 CP0 Status register. The interpretation of its
 * individual bits and any retry policy belong to the caller. */
static __inline__ unsigned sh3_status_read(void)
{
    unsigned status;
    __asm__ volatile ("mfc0 %0,$12" : "=r" (status));
    return status;
}

static __inline__ void sh3_status_enable(void)
{
    __asm__ volatile ("ei" : : : "memory");
}

static __inline__ void sh3_status_disable(void)
{
    __asm__ volatile ("di\n\tsync.p" : : : "memory");
}
