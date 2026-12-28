/* RPC command 4 reorders the first two words before calling the client. */
extern unsigned char D_003ccbc0[];
extern int D_003ccc40[3], D_003ccc00, D_003495c0;
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);

int iopheap_alloc_sys_memory(int first, int second, int third)
{
    if (D_003495c0 < 0)
        return 0;
    D_003ccc40[0] = second;
    D_003ccc40[1] = first;
    D_003ccc40[2] = third;
    if (sceSifCallRpc(D_003ccbc0, 4, 0, D_003ccc40, 12, &D_003ccc00, 4, 0, 0) < 0)
        return 0;
    return D_003ccc00;
}
