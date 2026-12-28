typedef struct {
    char padding[0x24];
    void *server;
} Client;

typedef struct {
    unsigned operation;
    unsigned pair[2];
    unsigned reserved;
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

int sceMcUnformat(unsigned first, unsigned second)
{
    Client *client = &D_003ce700;
    int status;
    if (!client->server)
        return -100;
    if (PollSema(D_0034c684) < 0)
        return -200;
    D_003ce780.pair[0] = first;
    D_003ce780.pair[1] = second;
    status = sceSifCallRpc(client, 0x11, 1, &D_003ce780, 0x30, &D_003cfcc0, 4, 0, 0);
    if (status == 0)
        D_0034c680 = 0x11;
    else
        SignalSema(D_0034c684);
    return status;
}



