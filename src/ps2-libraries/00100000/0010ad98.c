/* Read the reply through the EE uncached alias before releasing the semaphore. */
extern int D_0034ac80, D_0034ac28;
extern unsigned char D_0034bdd0[];
extern int scecd_begin_ncmd(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
extern int SignalSema(int);

int scecd_ncmd_disk_ready(void)
{
    int reply;
    if (!scecd_begin_ncmd(2))
        return 0;
    if (sceSifCallRpc(D_0034bdd0, 14, 0, 0, 0, &D_0034ac80, 4, 0, 0) < 0) {
        SignalSema(D_0034ac28);
        return 0;
    }
    reply = *(int *)((unsigned)&D_0034ac80 | 0x20000000u);
    SignalSema(D_0034ac28);
    return reply;
}
