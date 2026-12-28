/* Request and reply field meanings are provisional. */
extern int D_01f1e380[4];
extern int D_01f1e480;
extern unsigned char D_003792d0[];
extern int sceSifCallRpc(unsigned char *, int, int, int *, int, int *, int, int, int);
int dtx_rpc_create(int a0, int a1, int a2, int a3) {
    D_01f1e380[0] = a0;
    D_01f1e380[1] = a1;
    D_01f1e380[2] = a2;
    D_01f1e380[3] = a3;
    sceSifCallRpc(D_003792d0, 2, 0, D_01f1e380, 16, &D_01f1e480, 4, 0, 0);
    return D_01f1e480;
}
