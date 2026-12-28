typedef struct { char reserved[0x24]; void *server; } Client;
extern volatile int D_0034ac28, D_0034ac1c;
extern int D_0034ac10, D_0034ac38, D_003ce450;
extern char D_003ce458[];
extern const char D_003bb2f8[], D_003bb320[];
extern Client D_0034bdd0;
extern void scecd_init_semaphores(void);
extern int PollSema(int);
extern int kernel_tty_printf(const char *, ...);
extern void ReferThreadStatus(int, void *);
extern int sceCdSync(int);
extern void sceSifInitRpc(int);
extern int sceSifBindRpc(Client *, unsigned, int);
extern int SignalSema(int);

int scecd_begin_ncmd(int command)
{
    int retry;
    int semaphore;
    scecd_init_semaphores();
    semaphore = PollSema(D_0034ac28);
    if (D_0034ac28 != semaphore) {
        if (D_0034ac10 > 0)
            kernel_tty_printf(D_003bb2f8, command, D_0034ac1c);
        return 0;
    }
    D_0034ac1c = command;
    ReferThreadStatus(D_003ce450, D_003ce458);
    if (sceCdSync(1)) {
        SignalSema(D_0034ac28);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_0034ac38 < 0) {
        for (;;) {
            if (sceSifBindRpc(&D_0034bdd0, 0x80000595u, 0) < 0) {
                if (D_0034ac10 > 0)
                    kernel_tty_printf(D_003bb320);
                for (retry = 0x100000; retry--; )
                    ;
                continue;
            }
            if (D_0034bdd0.server)
                break;
            for (retry = 0x100000; retry--; )
                ;
        }
        D_0034ac38 = 0;
    }
    return 1;
}



