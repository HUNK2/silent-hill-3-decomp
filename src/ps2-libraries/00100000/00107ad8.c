typedef struct {
    unsigned operation;
    char path[252];
} Request;

extern int D_003495c0;
extern char D_003ccbc0[];
extern int D_003ccc00;
extern Request D_003ccc80;
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);

int sceSifLoadIopHeap(const char *path, unsigned operation)
{
    int i;
    if (D_003495c0 < 0)
        return 0;
    for (i = 0; i < 252; ++i)
        if (!(D_003ccc80.path[i] = path[i]))
            break;
    if (i == 252) {
        i = 251;
        D_003ccc80.path[251] = 0;
    }
    D_003ccc80.operation = operation;
    D_003ccc80.path[251] = 0;
    if (sceSifCallRpc(D_003ccbc0, 3, 0, &D_003ccc80, i + 5,
                     &D_003ccc00, 4, 0, 0) < 0)
        return -1;
    return D_003ccc00;
}
