typedef struct {
    int descriptor, open;
} Handle;

typedef struct {
    int semaphore;
    int *result;
    int result_size;
    int descriptor;
    unsigned operation;
    unsigned char input[1024];
    void *output;
    unsigned output_size;
    unsigned input_size;
} Request;

typedef struct {
    int count, max, init, waiting, attr, option;
} Semaphore;

extern Handle *fileio_get_descriptor(int);
extern void fileio_lock(int), fileio_unlock(void), sceFsInit(void);
extern int D_003495a4;
extern Request D_003cb400;
extern int D_003cc040[];
extern char D_003ccb00[];
extern int CreateSema(Semaphore *);
extern void DeleteSema(int), WaitSema(int), sceSifWriteBackDCache(void *, int);
extern void *memcpy(void *, const void *, unsigned);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);

int sceIoctl2(int index, unsigned operation, const void *input,
                 unsigned input_size, void *output, unsigned output_size)
{
    Request *request = &D_003cb400;
    Handle *handle = fileio_get_descriptor(index);
    Semaphore info;
    int semaphore, result, status;
    fileio_lock(0x1a);
    if (!D_003495a4)
        sceFsInit();
    if (!handle || !handle->open) {
        fileio_unlock();
        return -9;
    }
    if (input_size > 1024 || output_size > 1024) {
        fileio_unlock();
        return -22;
    }
    if (!input)
        request->input_size = 0;
    else
        memcpy(request->input, input, input_size);
    request->descriptor = handle->descriptor;
    request->operation = operation;
    request->input_size = input_size;
    info.max = 1;
    info.init = 0;
    info.option = 0;
    semaphore = CreateSema(&info);
    request->output_size = output_size;
    request->result = &result;
    request->result_size = 4;
    request->output = output;
    request->semaphore = semaphore;
    sceSifWriteBackDCache(&D_003cb400, sizeof(Request));
    if (sceSifCallRpc(D_003ccb00, 0x1a, 0, &D_003cb400, sizeof(Request),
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

