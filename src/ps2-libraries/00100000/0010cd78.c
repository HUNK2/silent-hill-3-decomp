typedef struct {
    char padding[0x24];
    void *server;
} Client;

typedef struct {
    unsigned first, second;
    unsigned mode, reserved;
    void *auxiliary;
    char path[1024];
} Request;

typedef struct {
    char reserved[32];
    char name[32];
} ExtraRequest;

extern Client D_003ce700;
extern Request D_003ce7b0;
extern ExtraRequest D_003ce740;
extern int D_003cfcc0, D_0034c680, D_0034c684;
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(Client *, int, int, void *, int, void *, int, int, int);
extern char *strncpy(char *, const char *, unsigned);
extern void FlushCache(int);

int sceMcSetFileInfo(unsigned first, unsigned second, const char *path, const void *extra, unsigned mode)
{
    Client *client = &D_003ce700;
    Request *request;
    int status;
    if (!client->server)
        return -100;
    if (PollSema(D_0034c684) < 0)
        return -200;
    if (!path || !*path) {
        SignalSema(D_0034c684);
        return -210;
    }
    mode &= 7;
    request = &D_003ce7b0;
    request->first = first;
    request->second = second;
    request->mode = mode;
    D_003ce740 = *(const ExtraRequest *)extra;
    request->auxiliary = &D_003ce740;
    strncpy(request->path, path, sizeof(request->path) - 1);
    request->path[sizeof(request->path) - 1] = '\0';
    FlushCache(0);
    status = sceSifCallRpc(client, 0xe, 1, request, sizeof(Request),
                        &D_003cfcc0, 4, 0, 0);
    if (status == 0)
        D_0034c680 = 0xe;
    else
        SignalSema(D_0034c684);
    return status;
}




