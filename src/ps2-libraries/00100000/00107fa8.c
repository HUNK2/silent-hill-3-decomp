/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int D_003495c8;
extern unsigned char D_003ccfa8[];
extern int memset(int, int, int);

int sceSifLoadFileReset(void)
{
    D_003495c8 = 0xffffffff;
    memset((int)D_003ccfa8,0,4);
    return 0;
}
