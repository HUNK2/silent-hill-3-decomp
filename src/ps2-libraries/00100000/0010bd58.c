/* Submit one synchronous command under the command semaphore. */
typedef struct { unsigned char prefix[0x24]; int bound; } Client;
extern Client D_003ce700;
extern int D_003ce780[12], D_003cfcc0, D_0034c684;
extern int PollSema(int), SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);

int sceMcGetSlotMax(int value)
{
    int result;
    if (D_003ce700.bound == 0)
        return -100;
    if (PollSema(D_0034c684) < 0)
        return -200;
    D_003ce780[1] = value;
    result = sceSifCallRpc(&D_003ce700, 21, 0, D_003ce780, sizeof(D_003ce780),
                          &D_003cfcc0, 4, 0, 0);
    if (result != 0) {
        SignalSema(D_0034c684);
        return result;
    }
    SignalSema(D_0034c684);
    return D_003cfcc0;
}
