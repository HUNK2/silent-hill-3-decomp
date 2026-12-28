/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0036c69c[];
extern int D_0036cf50;
extern int D_0036cf54;
extern int D_0036cf4c;
extern int D_0036ce20;
extern int D_0036cf48;
extern unsigned char D_0036cf28[];
extern unsigned char D_0036ce28[];
extern unsigned char D_0036ca20[];
extern unsigned char D_0036c6a0[];
extern int adxf_close_all(void);
extern int memset(int, int, int);

void adxf_finish(void)
{
    (*(int *)(D_0036c69c)) = (*(int *)(D_0036c69c)) + -1;
    if ((*(int *)(D_0036c69c)) == 0) {
        adxf_close_all();
        D_0036cf54 = -1;
        D_0036cf50 = 0;
        D_0036cf4c = 0;
        D_0036ce20 = 0;
        D_0036cf48 = 0;
        memset((int)D_0036cf28,0,0x20);
        memset((int)D_0036ce28,0xff,0x100);
        memset((int)D_0036ca20,0,0x400);
        memset((int)D_0036c6a0,0,0x380);
        return;
    }
}
