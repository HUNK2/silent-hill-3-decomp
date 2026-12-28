/* Read the reply through the EE uncached alias before releasing the semaphore. */
extern int D_0034be00, D_0034ac2c;
extern unsigned char D_0034c648[];
extern int scecd_begin_scmd(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
extern int SignalSema(int);

int sceCdGetError(void)
{
    int reply;
    if (!scecd_begin_scmd(3))
        return -1;
    if (sceSifCallRpc(D_0034c648, 4, 0, 0, 0, &D_0034be00, 4, 0, 0) < 0) {
        SignalSema(D_0034ac2c);
        return -1;
    }
    reply = *(int *)((unsigned)&D_0034be00 | 0x20000000u);
    SignalSema(D_0034ac2c);
    return reply;
}
