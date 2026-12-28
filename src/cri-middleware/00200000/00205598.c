/* Command words and service identifier are provisional. */
extern unsigned char D_003792d0[];
extern int D_01f1e380[], D_01f1e480[];
extern void svm_lock(void), svm_unlock(void);
extern int sceSifCallRpc(void *, int, int, int *, unsigned int, int *, unsigned int, int, int);

int dtx_call_server(int command, const int *input, int inputWords, int *output, int outputWords)
{
    int i;
    svm_lock();
    for (i = 0; i < inputWords; ++i)
        D_01f1e380[i] = input[i];
    sceSifCallRpc(D_003792d0, command + 0x400, 0, D_01f1e380, (unsigned)inputWords * 4,
                 D_01f1e480, (unsigned)outputWords * 4, 0, 0);
    for (i = 0; i < outputWords; ++i)
        output[i] = D_01f1e480[i];
    svm_unlock();
    return D_01f1e480[0];
}
