/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_00387a30[];
extern unsigned char D_00387a50[];
extern unsigned char D_01f208f8[];
extern unsigned char D_01f20900[];
extern int memset(int, int, int);

void svm_reset(void)
{
    int iVar1;
    int *puVar2;

    memset((int)D_00387a50,0,0x1c);
    memset((int)D_01f208f8,0,8);
    memset((int)D_01f20900,0,8);
    puVar2 = D_00387a30;
    iVar1 = 3;
    do {
        iVar1 = iVar1 + -1;
        *puVar2 = 0;
        puVar2 = puVar2 + 1;
    } while (-1 < iVar1);
}
