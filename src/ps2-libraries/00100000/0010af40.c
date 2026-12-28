typedef struct { char reserved[0x24]; void *server; } Client;
extern volatile int D_0034ac2c, D_0034ac18;
extern int D_0034ac10, D_0034ac48, D_003ce450;
extern char D_003ce458[];
extern const char D_003bb358[], D_003bb380[];
extern Client D_0034c648;
extern void scecd_init_semaphores(void);
extern int PollSema(int);
extern int kernel_tty_printf(const char *, ...);
extern void ReferThreadStatus(int, void *);
extern int sceCdSyncS(int);
extern void sceSifInitRpc(int);
extern int sceSifBindRpc(Client *, unsigned, int);
extern int SignalSema(int);

int scecd_begin_scmd(int command)
{
    int retry;
    int semaphore;
    scecd_init_semaphores();
    semaphore = PollSema(D_0034ac2c);
    if (D_0034ac2c != semaphore) {
        if (D_0034ac10 > 0)
            kernel_tty_printf(D_003bb358, command, D_0034ac18);
        return 0;
    }
    D_0034ac18 = command;
    ReferThreadStatus(D_003ce450, D_003ce458);
    if (sceCdSyncS(1)) {
        SignalSema(D_0034ac2c);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_0034ac48 < 0) {
        for (;;) {
            if (sceSifBindRpc(&D_0034c648, 0x80000593u, 0) < 0) {
                if (D_0034ac10 > 0)
                    kernel_tty_printf(D_003bb380);
                for (retry = 0x100000; retry--; )
                    ;
                continue;
            }
            if (D_0034c648.server)
                break;
            for (retry = 0x100000; retry--; )
                ;
        }
        D_0034ac48 = 0;
    }
    return 1;
}




