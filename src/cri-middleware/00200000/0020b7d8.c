/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Callback return and parameter types need independent confirmation. */
typedef int (*Callback)();

int ps2rna_get_free_samples(int arg0)
{
    int *piVar1;
    int iVar2;

    piVar1 = *(int **)(*(int *)(arg0 + 8) + 8);
    iVar2 = (**(Callback *)(*piVar1 + 0x24))(piVar1,0);
    return iVar2 / 2;
}
