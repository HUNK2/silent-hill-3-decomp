typedef struct {
    char reserved[0x24];
    void *server;
} Client;

extern Client D_003ccf80;
extern char D_003ccd80[], D_003ccfa8[];
extern int D_003495c8;
extern int sceSifBindRpc(Client *, unsigned, int);
extern int sceSifCallRpc(Client *, int, int, void *, int, void *, int, int, int);

int loadfile_init(void)
{
    if (D_003495c8 < 0) {
        while (1) {
            Client *client = &D_003ccf80;
            int delay;
            if (sceSifBindRpc(client, 0x80000006u, 0) < 0)
                return -1;
            if (client->server) {
                D_003495c8 = 0;
                if (sceSifCallRpc(client, 0xff, 0, 0, 0, D_003ccd80, 4, 0, 0) < 0)
                    return -65537;
                __builtin_memcpy(D_003ccfa8, D_003ccd80, 4);
                return 0;
            }
            for (delay = 0x100000; delay--; ) {
            }
        }
    }
    return 0;
}
