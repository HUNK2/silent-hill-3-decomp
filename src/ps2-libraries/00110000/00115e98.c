/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int dma_wait_address(int, int, int);

int sceDmaWatch(int arg0,unsigned arg1,int arg2,int arg3)
{
    int bVar1;

    if (arg2 == 1) {
        bVar1 = *(unsigned *)(arg0 + 0x10) < arg1;
    }
    else {
        dma_wait_address(arg0,arg1,arg3);
        bVar1 = 0;
    }
    return bVar1;
}
