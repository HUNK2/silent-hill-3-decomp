/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int D_003c99d4;
extern int D_00349510;
extern int DisableDmac(int);
extern int RemoveDmacHandler(int, int);

void sceSifExitCmd(void)
{
    DisableDmac(5);
    RemoveDmacHandler(5,D_003c99d4);
    D_00349510 = 0;
}
