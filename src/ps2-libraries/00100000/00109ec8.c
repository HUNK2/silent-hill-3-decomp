typedef struct {
    char reserved[0x24];
    void *server;
} RpcClient;

extern RpcClient D_003ce400;
extern const char D_003bb238[];
extern void sceSifInitRpc(int);
extern void FlushCache(int);
extern int sceSifBindRpc(RpcClient *, unsigned, int);
extern int kernel_tty_printf(const char *, ...);

int sceSdRemoteInit(void)
{
    sceSifInitRpc(0);
    do {
        int delay;
        if (sceSifBindRpc(&D_003ce400, 0x80000701u, 0) < 0) {
            kernel_tty_printf(D_003bb238);
            return -1;
        }
        for (delay = 10000; delay--; ) {
        }
    } while (!D_003ce400.server);
    FlushCache(0);
    return 0;
}
