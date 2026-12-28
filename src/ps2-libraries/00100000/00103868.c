/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int sif_rpc_next_ring_packet(int);
extern int sif_rpc_find_server(int, int);
extern int isceSifSendCmd(int, int, int, int, int, int);

void sif_rpc_on_bind(int arg0,int arg1)
{
    int uVar1;
    int uVar2;
    int lVar3;
    int iVar4;
    int iVar5;

    uVar2 = sif_rpc_next_ring_packet(arg1);
    uVar1 = *(int *)(arg0 + 0x14);
    iVar5 = (int)uVar2;
    *(int *)(iVar5 + 0x1c) = *(int *)(arg0 + 0x1c);
    *(int *)(iVar5 + 0x14) = uVar1;
    *(int *)(iVar5 + 0x20) = 0x80000009;
    lVar3 = sif_rpc_find_server(*(int *)(arg0 + 0x20),arg1);
    if (lVar3 == 0) {
        *(int *)(iVar5 + 0x24) = 0;
        *(int *)(iVar5 + 0x28) = 0;
        *(int *)(iVar5 + 0x2c) = 0;
    }
    else {
        iVar4 = (int)lVar3;
        *(int *)(iVar5 + 0x24) = iVar4;
        *(int *)(iVar5 + 0x28) = *(int *)(iVar4 + 8);
        *(int *)(iVar5 + 0x2c) = *(int *)(iVar4 + 0x14);
    }
    isceSifSendCmd(-2147483640,uVar2,0x40,0,0,0);
}
