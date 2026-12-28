/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int D_003495a4;
extern unsigned char D_003ccb28[];
extern int memset(int, int, int);

int sceFsReset(void)
{
    D_003495a4 = 0;
    memset((int)D_003ccb28,0,4);
    return 0;
}
