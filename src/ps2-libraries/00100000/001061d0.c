typedef struct {
    int id;
    int *out;
    int bytes;
    int input;
} Packet;

typedef struct {
    int count, max, init, waiting, attr, option;
} Semaphore;

extern int fileio_lock(int);
extern int fileio_unlock(void);
extern void sceFsInit(void);
extern int D_003495a4;
extern Packet D_003cb400;
extern int D_003cc040[];
extern char D_003ccb00[];
extern int CreateSema(Semaphore *);
extern void DeleteSema(int);
extern void WaitSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);

int fileio_add_driver(int input)
{
    Packet *packet = &D_003cb400;
    int semaphore, result, status;
    Semaphore info;

    fileio_lock(0xf);
    {
        register int initialized = D_003495a4;
        if (!initialized)
            sceFsInit();
    }
    packet->input = input;
    info.max = 1;
    info.init = 0;
    info.option = 0;
    semaphore = CreateSema(&info);
    packet->id = semaphore;
    packet->out = &result;
    packet->bytes = 4;
    if (sceSifCallRpc(D_003ccb00, 0xf, 0, packet, sizeof(Packet),
                     D_003cc040, 4, 0, 0) < 0) {
        DeleteSema(semaphore);
        fileio_unlock();
        return -1;
    }
    status = *(int *)((unsigned)D_003cc040 | 0x20000000u);
    fileio_unlock();
    if (!status) {
        DeleteSema(semaphore);
        return -1;
    }
    WaitSema(semaphore);
    DeleteSema(semaphore);
    return result;
}
