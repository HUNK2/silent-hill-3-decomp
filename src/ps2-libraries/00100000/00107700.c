/* Packet fields and result protocol inferred from the related RPC request at 00106838. */
typedef struct {
    int id;
    int *out;
    int bytes;
    unsigned size;
    void *data;
    char path[1024];
    char reserved[0x3f8];
} Packet;

typedef struct {
    int count, max, init, waiting, attr, option;
} Semaphore;

extern void fileio_lock(int), fileio_unlock(void), sceFsInit(void);
extern int D_003495a4;
extern Packet D_003cb400;
extern int D_003cc040[];
extern char D_003ccb00[];
extern int CreateSema(Semaphore *);
extern void DeleteSema(int), WaitSema(int), sceSifWriteBackDCache(void *, int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);

int fileio_read_link(const char *path, void *data, unsigned size)
{
    Packet *packet = &D_003cb400;
    int i, semaphore, result, status;
    Semaphore info;

    fileio_lock(0x11);
    if (!D_003495a4)
        sceFsInit();
    for (i = 0; i < 1024; ++i)
        if (!(packet->path[i] = path[i]))
            break;
    if (i == 1024)
        packet->path[1023] = 0;
    if (size >= 1024)
        size = 1023;
    packet->data = data;
    packet->size = size;
    sceSifWriteBackDCache(data, size);
    info.max = 1;
    info.init = 0;
    info.option = 0;
    semaphore = CreateSema(&info);
    packet->out = &result;
    packet->id = semaphore;
    packet->bytes = 4;
    if (sceSifCallRpc(D_003ccb00, 0x19, 0, &D_003cb400, sizeof(Packet),
                     D_003cc040, 4, 0, 0) < 0) {
        DeleteSema(semaphore);
        fileio_unlock();
        return -11;
    }
    status = *(int *)((unsigned)D_003cc040 | 0x20000000u);
    fileio_unlock();
    if (!status) {
        DeleteSema(semaphore);
        return -11;
    }
    WaitSema(semaphore);
    DeleteSema(semaphore);
    return result;
}


