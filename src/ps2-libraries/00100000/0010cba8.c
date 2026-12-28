typedef struct {
    char padding[0x24];
    void *server;
} Client;

typedef struct {
    unsigned first;
    unsigned second;
    unsigned reserved[3];
    char path[1024];
} Request;

extern Client D_003ce700;
extern Request D_003ce7b0;
extern int D_003cfcc0, D_0034c680, D_0034c684;
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(Client *, int, int, void *, int, void *, int, int, int);
extern char *strncpy(char *, const char *, unsigned);

int sceMcDelete(unsigned first, unsigned second, const char *path)
{
    Client *client = &D_003ce700;
    int status;
    if (!client->server)
        return -100;
    if (PollSema(D_0034c684) < 0)
        return -200;
    if (!path || !*path) {
        SignalSema(D_0034c684);
        return -210;
    }
    strncpy(D_003ce7b0.path, path, sizeof(D_003ce7b0.path) - 1);
    D_003ce7b0.first = first;
    D_003ce7b0.second = second;
    D_003ce7b0.path[sizeof(D_003ce7b0.path) - 1] = '\0';
    D_003ce7b0.reserved[0] = 0;
    status = sceSifCallRpc(client, 0xf, 1, &D_003ce7b0, sizeof(Request),
                        &D_003cfcc0, 4, 0, 0);
    if (status == 0)
        D_0034c680 = 0xf;
    else
        SignalSema(D_0034c684);
    return status;
}
