/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void _Bfree(int arg0,int arg1)
{
    int *puVar1;
    int *puVar2;

    puVar2 = (int *)arg1;
    if (arg1 != 0) {
        puVar1 = (int *)(puVar2[1] * 4 + *(int *)(arg0 + 0x4c));
        *puVar2 = *puVar1;
        *puVar1 = puVar2;
    }
}
