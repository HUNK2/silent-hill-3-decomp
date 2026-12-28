typedef struct {
    char padding[0x24];
    void *server;
} Client;

typedef struct {
    unsigned operation, reserved[2];
    int size;
    unsigned reserved2[2];
    void *input;
    void *output;
    unsigned tail[4];
} Request;

extern Client D_003ce700;
extern Request D_003ce780;
extern int D_003cfcc0, D_0034c680, D_0034c684;
extern unsigned char D_003cec00[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(Client *, int, int, void *, int, void *, int, void (*)(void *), void *);
extern void sceSifWriteBackDCache(void *, int);
extern void mc_read_end(void *);

int sceMcRead(unsigned operation, void *input, int size)
{
    Client *client = &D_003ce700;
    Request *request;
    unsigned char *output;
    int status;
    if (!client->server)
        return -100;
    if (PollSema(D_0034c684) < 0)
        return -200;
    request = &D_003ce780;
    output = D_003cec00;
    request->operation = operation;
    request->output = output;
    request->input = input;
    request->size = size;
    sceSifWriteBackDCache(input, size);
    sceSifWriteBackDCache(output, 0xc0);
    status = sceSifCallRpc(client, 5, 1, request, sizeof(Request),
                        &D_003cfcc0, 4, mc_read_end, output);
    if (status == 0)
        D_0034c680 = 5;
    else
        SignalSema(D_0034c684);
    return status;
}
