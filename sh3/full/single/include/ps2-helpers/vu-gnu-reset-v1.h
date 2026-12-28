/* Set the reset bit for VU0 or VU1 in FBRST while keeping all other
 * control bits unchanged. Synchronize after the control write. */
static __inline__ void sh3_gvu_reset0(void)
{
    unsigned control;
    __asm__ volatile ("cfc2 %0,$28\n\tori %0,%0,2\n\tctc2 %0,$28\n\tsync.p"
                      : "=r" (control) : : "memory");
}

static __inline__ void sh3_gvu_reset1(void)
{
    unsigned control;
    __asm__ volatile ("cfc2 %0,$28\n\tori %0,%0,512\n\tctc2 %0,$28\n\tsync.p"
                      : "=r" (control) : : "memory");
}
