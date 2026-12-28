/* Update the registered value while preserving the caller's interrupt state. */
extern unsigned D_003ce440;
extern int sceCdSync(int), DIntr(void), EIntr(void);

unsigned sceCdCallback(unsigned value)
{
    int interrupts;
    unsigned previous;
    if (sceCdSync(1) != 0)
        return 0;
    interrupts = DIntr();
    previous = D_003ce440;
    D_003ce440 = value;
    if (interrupts)
        EIntr();
    return previous;
}
