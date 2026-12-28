/* CD-ROM RPC packet and callback fields are inferred from the command routines. */
typedef struct { unsigned char prefix[0x24]; int bound; } Client;
typedef struct {
    int request, channel, mode, count;
    void *destination;
    char path[0x400];
} Request;
typedef void (*Reply)(char *);
extern Client D_003ce700;
extern Request D_003ce7b0;
extern int D_003cfcc0, D_0034c684, D_0034c680;
extern int PollSema(int), SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, Reply, char *);
extern char *strncpy(char *, const char *, unsigned);
extern char D_003cecc0[];
extern void sceSifWriteBackDCache(void *, int), mc_chdir_end(char *);

int sceMcChdir(int request, int channel, const char *path, char *output)
{
    int result;
    if (D_003ce700.bound == 0)
        return -100;
    if (PollSema(D_0034c684) < 0)
        return -200;
    if (path == 0 || *path == 0) {
        SignalSema(D_0034c684);
        return -210;
    }
    D_003ce7b0.request = request;
    D_003ce7b0.destination = D_003cecc0;
    D_003ce7b0.channel = channel;
    strncpy(D_003ce7b0.path, path, 0x3ff);
    D_003ce7b0.path[0x3ff] = 0;
    sceSifWriteBackDCache(D_003cecc0, 0x400);
    result = sceSifCallRpc(&D_003ce700, 12, 1, &D_003ce7b0,
                          sizeof(Request), &D_003cfcc0, 4, mc_chdir_end, output);
    if (result == 0)
        D_0034c680 = 12;
    else
        SignalSema(D_0034c684);
    return result;
}
