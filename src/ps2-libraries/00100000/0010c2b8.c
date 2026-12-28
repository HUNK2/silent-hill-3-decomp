typedef struct {
    char padding[0x24];
    void *server;
} Client;

typedef struct {
    unsigned operation;
    unsigned reserved[2];
    int remainder;
    unsigned reserved2;
    unsigned prefix_size;
    const unsigned char *remaining_data;
    unsigned reserved3;
    unsigned char prefix[16];
} Request;

extern Client D_003ce700;
extern Request D_003ce780;
extern int D_003cfcc0, D_0034c680, D_0034c684;
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(Client *, int, int, void *, int, void *, int, int, int);
extern void FlushCache(int);

int sceMcWrite(unsigned operation, const unsigned char *data, int size)
{
    unsigned i;
    int status;
    unsigned aligned, base, lead;
    if (!D_003ce700.server)
        return -100;
    if (PollSema(D_0034c684) < 0)
        return -200;

    D_003ce780.operation = operation;
    if (size <= 16) {
        D_003ce780.prefix_size = size;
        D_003ce780.remainder = 0;
        D_003ce780.remaining_data = 0;
    } else {
        aligned = ((unsigned)data - 1) & 0xfffffff0;
        base = (unsigned)data - 16;
        lead = aligned - base;
        D_003ce780.remainder = size - lead;
        D_003ce780.prefix_size = lead;
        D_003ce780.remaining_data = data + lead;
    }
    for (i = 0; i < D_003ce780.prefix_size; ++i)
        D_003ce780.prefix[i] = data[i];
    FlushCache(0);

    status = sceSifCallRpc(&D_003ce700, 6, 1, &D_003ce780, sizeof(Request),
                        &D_003cfcc0, 4, 0, 0);
    if (status == 0)
        D_0034c680 = 6;
    else
        SignalSema(D_0034c684);
    return status;
}


