extern int D_0034c680, D_0034c684, D_003cfcc0;
extern char D_003ce700[];
extern int sceSifCheckStatRpc(void *);
extern void mc_delay_thread(unsigned short);
extern int SignalSema(int);

int sceMcSync(int mode, int *request, int *result)
{
    int busy;
    if (!D_0034c680)
        return -1;
    busy = sceSifCheckStatRpc(D_003ce700);
    if (!mode && busy) {
        while (sceSifCheckStatRpc(D_003ce700))
            mc_delay_thread(60);
        busy = 0;
    }
    busy = !busy;
    if (request)
        *request = D_0034c680;
    if (busy) {
        D_0034c680 = 0;
        if (result)
            *result = D_003cfcc0;
        SignalSema(D_0034c684);
    }
    return busy;
}
