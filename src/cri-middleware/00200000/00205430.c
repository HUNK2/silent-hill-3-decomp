/* RPC client fields and the server-ready word are provisional. */
typedef struct {
    unsigned char reserved[36];
    int server;
} Client;

extern Client D_003792d0;
extern int D_00378e74, D_00378e8c;
extern const char D_003c2958[];
extern int sceSifBindRpc(Client *, int, int);
extern void debug_printf(const char *, ...);

void DTX_Init(void)
{
    if (!D_00378e8c) {
        Client *client;
        do {
            int delay;
            int stop;
            if (sceSifBindRpc(&D_003792d0, D_00378e74, 0) < 0) {
                debug_printf(D_003c2958);
                for (;;) {
                }
            }
            client = &D_003792d0;
            if (client->server != 0)
                break;
            stop = -1;
            for (delay = 0xffff; delay != stop; delay -= 4) {
            }
        } while (1);
    }
    ++D_00378e8c;
}





