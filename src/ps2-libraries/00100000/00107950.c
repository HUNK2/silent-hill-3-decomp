/* RPC command 1 passes a single 32-bit input after the client is ready. */
extern unsigned char D_003ccbc0[];
extern int D_003ccc40, D_003ccc00, D_003495c0;
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);

int sceSifAllocIopHeap(int value)
{
    if (D_003495c0 < 0)
        return 0;
    D_003ccc40 = value;
    if (sceSifCallRpc(D_003ccbc0, 1, 0, &D_003ccc40, 4, &D_003ccc00, 4, 0, 0) < 0)
        return 0;
    return D_003ccc00;
}
