/* Command 0x16 uses state 8 while the RPC is in flight. */
extern unsigned char D_0034c648[];
extern int D_0034be00;
extern volatile int D_0034ac54, D_0034ac2c;
extern int scecd_begin_scmd(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
extern int SignalSema(int);

int sceCdBreak(void)
{
    int reply;
    if (!scecd_begin_scmd(30))
        return 0;
    D_0034ac54 = 8;
    if (sceSifCallRpc(D_0034c648, 22, 0, 0, 0, &D_0034be00, 4, 0, 0) < 0) {
        SignalSema(D_0034ac2c);
        D_0034ac54 = 0;
        return 0;
    }
    D_0034ac54 = 0;
    reply = *(int *)((unsigned)&D_0034be00 | 0x20000000u);
    SignalSema(D_0034ac2c);
    return reply;
}
