/* Request fields and callback types are provisional. */
extern int D_01f1e380;
extern unsigned char D_003792d0[];
extern unsigned char D_01f1e480[];
extern int sceSifCallRpc(unsigned char *, int, int, int *, int, unsigned char *, int, int, int);
void dtx_rpc_destroy(int a0) {
    int *p = &D_01f1e380;
    *p = a0;
    sceSifCallRpc(D_003792d0, 3, 0, p, 4, D_01f1e480, 0, 0, 0);
}
