/* Interrupt-context query of the current EE thread ID. This zero-argument
 * operation returns the low word of v0 and preserves the caller's a0. */
static __inline__ int sh3_gthread_current(void)
{
    register int id __asm__("$2");
    __asm__ volatile ("addiu $3,$0,-47\n\tsyscall" : "=r" (id) : : "$3", "memory");
    return id;
}
