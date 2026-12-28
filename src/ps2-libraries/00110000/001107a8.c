/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0034cde4[];
extern int D_0034cde0;
extern int D_00349c38;
extern int SignalSema(int);

void __malloc_unlock(void)
{
    (*(int *)(D_0034cde4)) = (*(int *)(D_0034cde4)) + -1;
    if ((*(int *)(D_0034cde4)) == 0) {
        D_0034cde0 = 0xffffffff;
        SignalSema(D_00349c38);
        return;
    }
}
