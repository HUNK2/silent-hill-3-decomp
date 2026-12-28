/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_00378e84[];
extern unsigned char D_003c28a8[];
extern int sprintf(int, int, ...);

void dtx_fill_test_data(int arg0,int arg1,int arg2)
{
    unsigned char *puVar1;
    int iVar2;

    iVar2 = 0;
    if (0 < arg2) {
        do {
            puVar1 = (unsigned char *)(arg1 + iVar2);
            iVar2 = iVar2 + 1;
            *puVar1 = 0xaa;
        } while (iVar2 < arg2);
    }
    sprintf(arg1,(int)D_003c28a8,(*(int *)(D_00378e84)));
    (*(int *)(D_00378e84)) = (*(int *)(D_00378e84)) + 1;
}
