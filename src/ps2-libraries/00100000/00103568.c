/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern int sif_rpc_next_ring_packet(int);

int sif_rpc_get_reply_packet(int arg0,int arg1)
{
    int iVar1;

    if ((arg1 < 0) || (*(int *)(arg0 + 0x20) <= arg1)) {
        iVar1 = sif_rpc_next_ring_packet(arg0);
    }
    else {
        iVar1 = *(int *)(arg0 + 0x1c) + arg1 * 0x40;
    }
    return iVar1;
}
