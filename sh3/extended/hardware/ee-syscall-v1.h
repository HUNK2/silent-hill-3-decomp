/* PS2 EE kernel trap. The caller supplies a signed 16-bit service number.
 * The four GP argument registers are an untyped ABI view, not a claim
 * that every service uses all four. The return value is the low word of v0.
 */
static __inline__ int sh3_ee_syscall(int service, int p0, int p1, int p2, int p3)
{
    register int a0 __asm__("$4") = p0;
    register int a1 __asm__("$5") = p1;
    register int a2 __asm__("$6") = p2;
    register int a3 __asm__("$7") = p3;
    register int result __asm__("$2");
    __asm__ volatile ("addiu $3,$0,%1\n\tsyscall"
                      : "=r" (result)
                      : "I" (service), "r" (a0), "r" (a1), "r" (a2), "r" (a3)
                      : "$3", "memory");
    return result;
}
