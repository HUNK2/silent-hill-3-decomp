/* Submit one asynchronous command under the command semaphore. */
typedef struct { unsigned char prefix[0x24]; int bound; } Client;
extern Client D_003ce700;
extern int D_003ce780[12], D_003cfcc0, D_0034c684, D_0034c680;
extern int PollSema(int), SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);

int sceMcChangeThreadPriority(int value)
{
    int result;
    if (D_003ce700.bound == 0)
        return -100;
    if (PollSema(D_0034c684) < 0)
        return -200;
    D_003ce780[5] = value;
    result = sceSifCallRpc(&D_003ce700, 20, 1, D_003ce780, sizeof(D_003ce780),
                          &D_003cfcc0, 4, 0, 0);
    if (result == 0)
        D_0034c680 = 20;
    else
        SignalSema(D_0034c684);
    return result;
}
