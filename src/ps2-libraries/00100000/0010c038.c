typedef struct {
    char padding[0x24];
    void *server;
} Client;

typedef struct {
    unsigned operation;
    unsigned reserved[3];
    unsigned value;
    unsigned flags;
    unsigned tail[6];
} Request;

extern Client D_003ce700;
extern Request D_003ce780;
extern int D_003cfcc0, D_0034c680, D_0034c684;
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(Client *, int, int, void *, int, void *, int, int, int);

int sceMcSeek(unsigned operation, unsigned value, unsigned flags)
{
    Client *client = &D_003ce700;
    int status;
    if (!client->server)
        return -100;
    if (PollSema(D_0034c684) < 0)
        return -200;
    D_003ce780.operation = operation;
    D_003ce780.value = value;
    D_003ce780.flags = flags;
    status = sceSifCallRpc(client, 4, 1, &D_003ce780, 0x30, &D_003cfcc0, 4, 0, 0);
    if (status == 0)
        D_0034c680 = 4;
    else
        SignalSema(D_0034c684);
    return status;
}

