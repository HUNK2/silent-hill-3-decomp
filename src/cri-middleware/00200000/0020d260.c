/* Ghidra draft. Types, field offsets and prototypes are provisional. */

int sj_uni_get_num_chunks(int arg0,int arg1)
{
    int *puVar1;
    int iVar2;

    iVar2 = 0;
    for (puVar1 = *(int **)(arg1 * 4 + arg0 + 0x18); puVar1 != (int *)0x0;
            puVar1 = (int *)*puVar1) {
        iVar2 = iVar2 + 1;
    }
    return iVar2;
}
