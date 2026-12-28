/* Bind the RPC client and retry while the server pointer is unset. */
typedef struct {
    char reserved[0x24];
    void *server;
} Client;

extern Client D_003ccbc0;
extern int D_003495c0;
extern int sceSifBindRpc(Client *, unsigned, int);

int sceSifInitIopHeap(void)
{
    int delay;

    while (1) {
        if (sceSifBindRpc(&D_003ccbc0, 0x80000003u, 0) < 0)
            return -1;
        if (D_003ccbc0.server) {
            D_003495c0 = 0;
            break;
        }
        for (delay = 0x100000; delay--; ) {
        }
    }
    return 0;
}
