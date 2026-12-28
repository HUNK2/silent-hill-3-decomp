typedef struct {
    int start, count;
    void *buffer;
    unsigned char mode[3];
    void *info;
    int *status;
} ReadArgs;

extern ReadArgs D_0034ad00;
extern volatile int D_0034ac34;
extern volatile int D_0034ac28;
extern int D_0034ac10, D_0034bdc0;
extern volatile int D_0034ac54, D_0034ac30;
extern char D_0034bd00[], D_0034bdd0[];
extern const char D_003bb410[], D_003bb428[];
extern int scecd_ncmd_disk_ready(void);
extern int scecd_begin_ncmd(int);
extern void sceSifWriteBackDCache(void *, int);
extern int kernel_tty_printf(const char *, ...);
extern void scecd_on_read_end(void *);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void (*)(void *), void *);
extern int SignalSema(int);

int sceCdRead(int start, int count, void *buffer, const unsigned char *mode)
{
    ReadArgs *args = &D_0034ad00;
    int bytes;

    if (!(D_0034ac34 & 1) && scecd_ncmd_disk_ready() == 6)
        return 0;
    if (!scecd_begin_ncmd(4))
        return 0;

    args->start = start;
    args->count = count;
    args->buffer = buffer;
    args->mode[0] = mode[0];
    args->mode[1] = mode[1];
    args->mode[2] = mode[2];
    args->info = D_0034bd00;
    args->status = &D_0034bdc0;

    switch (mode[2]) {
    case 0:
        bytes = count * 0x800;
        break;
    case 1:
        bytes = count * 0x918;
        break;
    case 2:
        bytes = count * 0x924;
        break;
    default:
        bytes = count * 0x800;
        break;
    }
    D_0034bdc0 = 0;
    if (!(D_0034ac34 & 2))
        sceSifWriteBackDCache(buffer, bytes);
    sceSifWriteBackDCache(D_0034bd00, 0x90);
    sceSifWriteBackDCache(args, 0x18);
    sceSifWriteBackDCache(&D_0034bdc0, 4);
    if (D_0034ac10 > 0)
        kernel_tty_printf(D_003bb410);
    D_0034ac54 = 1;
    D_0034ac30 = 1;
    if (sceSifCallRpc(D_0034bdd0, 1, 1, args, 0x18, 0, 0, scecd_on_read_end, D_0034bd00) < 0) {
        D_0034ac54 = 0;
        D_0034ac30 = 0;
        SignalSema(D_0034ac28);
        return 0;
    }
    if (D_0034ac10 > 0)
        kernel_tty_printf(D_003bb428);
    return 1;
}



