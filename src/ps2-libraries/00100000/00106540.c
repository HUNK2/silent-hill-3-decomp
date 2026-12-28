typedef struct {
    int descriptor, open;
} Handle;

typedef struct {
    int id;
    int *out;
    int bytes;
    int descriptor, flags;
    int reserved[3];
} Packet;

typedef struct {
    int count, max, init, waiting, attr, option;
} Semaphore;

extern Handle *fileio_get_descriptor(int);
extern void fileio_lock(int), fileio_unlock(void);
extern int D_003495a4;
extern Packet D_003cb400;
extern int D_003cc040[];
extern char D_003ccb00[];
extern int CreateSema(Semaphore *);
extern void DeleteSema(int), WaitSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);

int fileio_read_directory(int index, int flags)
{
    Packet *packet = &D_003cb400;
    Handle *handle = fileio_get_descriptor(index);
    int semaphore, result, status;
    Semaphore info;

    fileio_lock(0xb);
    if (!D_003495a4) {
        fileio_unlock();
        return -1;
    }
    if (!handle || !handle->open) {
        fileio_unlock();
        return -9;
    }
    packet->descriptor = handle->descriptor;
    packet->flags = flags;
    info.max = 1;
    info.init = 0;
    info.option = 0;
    semaphore = CreateSema(&info);
    packet->id = semaphore;
    packet->out = &result;
    packet->bytes = 4;
    if (sceSifCallRpc(D_003ccb00, 0xb, 0, packet, sizeof(Packet),
                     D_003cc040, 4, 0, 0) < 0) {
        WaitSema(semaphore);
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
