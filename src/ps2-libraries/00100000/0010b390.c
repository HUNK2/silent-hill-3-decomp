typedef struct { char fields[0x24]; void *server; } Client;
extern volatile int D_0034ac2c;
extern int D_0034ac10, D_0034ac44, D_003ce6d0, D_0034be00;
extern Client D_003ce690;
extern const char D_003bb3c8[], D_003bb3d8[], D_003bb3f8[];
extern int kernel_tty_printf(const char *, ...);
extern void scecd_init_semaphores(void);
extern int PollSema(int);
extern int sceCdSyncS(int);
extern void sceSifInitRpc(int);
extern int sceSifBindRpc(Client *, unsigned, int);
extern void sceSifWriteBackDCache(void *, int);
extern int sceSifCallRpc(Client *, int, int, void *, int, void *, int, int, int);
extern int SignalSema(int);

int sceCdDiskReady(int mode)
{
    int sem, retry, reply;
    int *output;
    if (D_0034ac10 > 0)
        kernel_tty_printf(D_003bb3c8);
    scecd_init_semaphores();
    sem = PollSema(D_0034ac2c);
    if (D_0034ac2c != sem)
        return 6;
    if (sceCdSyncS(1)) {
        SignalSema(D_0034ac2c);
        return mode != 8 ? 6 : -1;
    }
    sceSifInitRpc(0);
    if (D_0034ac44 < 0) {
        for (;;) {
            if (sceSifBindRpc(&D_003ce690, 0x8000059au, 0) < 0) {
                if (D_0034ac10 > 0)
                    kernel_tty_printf(D_003bb3d8);
                for (retry = 0x100000; retry--; )
                    ;
                continue;
            }
            if (D_003ce690.server) {
                D_0034ac44 = 0;
                break;
            }
            for (retry = 0x100000; retry--; )
                ;
        }
    }
    D_003ce6d0 = mode;
    sceSifWriteBackDCache(&D_003ce6d0, 4);
    output = &D_0034be00;
    if (sceSifCallRpc(&D_003ce690, 0, 0, &D_003ce6d0, 4, output, 4, 0, 0) < 0) {
        SignalSema(D_0034ac2c);
        return mode != 8 ? 6 : -1;
    }
    if (D_0034ac10 > 0)
        kernel_tty_printf(D_003bb3f8);
    reply = *(int *)((unsigned)output | 0x20000000u);
    SignalSema(D_0034ac2c);
    return reply;

}




