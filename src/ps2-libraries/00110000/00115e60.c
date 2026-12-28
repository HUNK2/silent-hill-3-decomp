/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int dma_wait_idle(int);

unsigned sceDmaSync(int arg0,int arg1)
{
    unsigned uVar1;

    if ((int)arg1 == 1) {
        uVar1 = (int)(int)(*(unsigned *)arg0 >> 8) & 1;
    }
    else {
        dma_wait_idle(arg0);
        uVar1 = 0;
    }
    return uVar1;
}
