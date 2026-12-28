typedef struct { int count, max, initial, waiting, attr, option; } Semaphore;
typedef struct { char fields[0x24]; void *server; } Client;
extern int D_0034c684, D_003cfcc0[];
extern char D_003ce780[];
extern Client D_003ce700;
extern const char D_003bb478[], D_003bb490[], D_003bb4b8[];
extern int CreateSema(Semaphore *);
extern int sceMcSync(int, int *, int *);
extern int WaitSema(int);
extern void sceSifInitRpc(int);
extern int sceSifBindRpc(Client *, unsigned, int);
extern int kernel_tty_printf(const char *, ...);
extern int sceSifCallRpc(Client *, int, int, void *, int, void *, int, int, int);
extern int SignalSema(int);

int sceMcInit(void)
{
    int status, retry;
    Semaphore sem;
    if (D_0034c684 < 0) {
        sem.option = 0;
        sem.initial = 1;
        sem.max = 1;
        D_0034c684 = CreateSema(&sem);
    }
    sceMcSync(0, 0, 0);
    WaitSema(D_0034c684);
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&D_003ce700, 0x80000400u, 0) < 0) {
            kernel_tty_printf(D_003bb478);
            while (1)
                ;
        }
        if (D_003ce700.server != 0)
            break;
        retry = 0x100000;
        while (--retry)
            ;
    }
    status = sceSifCallRpc(&D_003ce700, 0xfe, 0, D_003ce780, 0x30, D_003cfcc0, 0xc, 0, 0);
    SignalSema(D_0034c684);
    if (status < 0) {
        D_003ce700.server = 0;
        return status - 100;
    }
    if (D_003cfcc0[1] < 0x20a) {
        kernel_tty_printf(D_003bb490);
        D_003ce700.server = 0;
        return -120;
    }
    if (D_003cfcc0[2] < 0x20e) {
        kernel_tty_printf(D_003bb4b8);
        D_003ce700.server = 0;
        return -121;
    }
    return D_003cfcc0[0];
}
