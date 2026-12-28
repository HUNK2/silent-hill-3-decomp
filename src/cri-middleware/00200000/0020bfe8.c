/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Callback return and parameter types need independent confirmation. */
typedef void (*Callback)(int, int);
extern void sj_lock(void);
extern void sj_unlock(void);

void sj_mem_get_chunk(int source, int command, int count, int *result)
{
    Callback pcVar1;
    int iVar2;
    int iVar3;
    int iVar4;
    int iVar5;

    sj_lock();
    if (command == 0) {
        *result = result[1] = 0;
    }
    else if (command == 1) {
        iVar2 = *(int *)(source + 0x14);
        iVar5 = *(int *)(source + 0xc);
        if (count <= *(int *)(source + 0xc)) {
            iVar5 = count;
        }
        result[1] = iVar5;
        iVar3 = *(int *)(source + 0x10);
        iVar4 = *(int *)(source + 0xc);
        *(int *)(source + 0x10) = iVar3 + iVar5;
        *result = iVar2 + iVar3;
        *(int *)(source + 0xc) = iVar4 - result[1];
    }
    else {
        pcVar1 = *(Callback *)(source + 0x1c);
        *result = result[1] = 0;
        if (pcVar1 != (Callback )0x0) {
            (*pcVar1)(*(int *)(source + 0x20),-3);
        }
    }
    sj_unlock();
}

