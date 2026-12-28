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
extern void sceSifWriteBackDCache(void *, int);

int sceMcGetDir(int request, int channel, const char *path, int mode,
                  int count, void *destination)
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
    D_003ce7b0.channel = channel;
    D_003ce7b0.mode = mode;
    D_003ce7b0.count = count;
    D_003ce7b0.destination = destination;
    strncpy(D_003ce7b0.path, path, 0x3ff);
    D_003ce7b0.path[0x3ff] = 0;
    if (count >= 0)
        sceSifWriteBackDCache(destination, (int)((unsigned)count * 64));
    result = sceSifCallRpc(&D_003ce700, 13, 1, &D_003ce7b0,
                          sizeof(Request), &D_003cfcc0, 4, 0, 0);
    if (result == 0)
        D_0034c680 = 13;
    else
        SignalSema(D_0034c684);
    return result;
}
