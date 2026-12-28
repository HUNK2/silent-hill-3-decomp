extern int D_003495c0;
extern unsigned char D_003ccbc0[];
extern unsigned int D_003ccc00;
extern int D_003ccc40;
extern int sceSifCallRpc(void *, unsigned int, int, void *, int, void *, int,
                        void (*)(void *), void *);

unsigned int iopheap_query_block_size(int request)
{
    if (D_003495c0 < 0)
        return 0;
    D_003ccc40 = request;
    if (sceSifCallRpc(D_003ccbc0, 9, 0, &D_003ccc40, 4, &D_003ccc00, 4, 0, 0) < 0)
        return 0xffffffffu;
    return D_003ccc00;
}
