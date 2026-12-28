/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_003bb6b0[];
extern unsigned char D_003bb6a0[];
extern int strcmp(int, int);

unsigned char * _setlocale_r(int arg0,int arg1,int arg2)
{
    int lVar1;

    if (arg2 != 0) {
        lVar1 = strcmp(arg2,(int)D_003bb6b0);
        if ((lVar1 != 0) && (lVar1 = strcmp(arg2,(int)D_003bb6a0), lVar1 != 0)) {
            return (unsigned char *)0x0;
        }
        *(int *)(arg0 + 0x30) = arg1;
        *(int *)(arg0 + 0x34) = arg2;
    }
    return D_003bb6b0;
}
