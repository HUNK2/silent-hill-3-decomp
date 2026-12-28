typedef struct {
    char padding[0x24];
    void *server;
} Client;

typedef struct {
    unsigned reserved;
    unsigned first, second;
    int want_third, want_second, want_first;
    unsigned reserved2;
    void *output;
    unsigned reserved3[4];
} Request;

extern Client D_003ce700;
extern Request D_003ce780;
extern int D_003cfcc0, D_0034c680, D_0034c684;
extern void *D_003ce728, *D_003ce72c, *D_003ce730;
extern unsigned char D_003cec00[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(Client *, int, int, void *, int, void *, int, void (*)(void *), void *);
extern void sceSifWriteBackDCache(void *, int);
extern void mc_get_info_end(void *);

int sceMcGetInfo(unsigned first, unsigned second, void *out_first,
                 void *out_second, void *out_third)
{
    int status;
    if (!D_003ce700.server)
        return -100;
    if (PollSema(D_0034c684) < 0)
        return -200;
    D_003ce780.first = first;
    D_003ce780.second = second;
    D_003ce780.output = D_003cec00;
    if (out_first)
        D_003ce780.want_first = 1;
    else
        D_003ce780.want_first = 0;
    if (out_second)
        D_003ce780.want_second = 1;
    else
        D_003ce780.want_second = 0;
    if (out_third)
        D_003ce780.want_third = 1;
    else
        D_003ce780.want_third = 0;
    D_003ce728 = out_first;
    D_003ce72c = out_second;
    D_003ce730 = out_third;
    sceSifWriteBackDCache(D_003cec00, 0xc0);
    status = sceSifCallRpc(&D_003ce700, 1, 1, &D_003ce780, sizeof(Request),
                        &D_003cfcc0, 4, mc_get_info_end, D_003cec00);
    if (status == 0)
        D_0034c680 = 1;
    else
        SignalSema(D_0034c684);
    return status;
}
