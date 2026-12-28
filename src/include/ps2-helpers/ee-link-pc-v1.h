/* Read the low 32 bits of the EE link register at this call site.
 * Capture before further calls. No stack walking or saved-frame access. */
static inline unsigned sh3_link_pc(void)
{
    unsigned address;
    asm {
        addiu address, ra, 0
    }
    return address;
}
