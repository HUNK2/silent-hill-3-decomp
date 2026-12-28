/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int D_0036c590;
extern int D_0036c594;
extern unsigned char D_0036c598[];
extern int memset(int, int, int);

void cri_error_finish(void)
{
    memset((int)D_0036c598,0,0x100);
    D_0036c590 = 0;
    D_0036c594 = 0;
}
