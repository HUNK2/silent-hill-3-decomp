typedef struct {
    int count, max, init, waiting, attr, option;
} Semaphore;
typedef struct {
    unsigned attributes;
    void (*entry)(void *);
    void *stack;
    int stack_size;
    void *global_pointer;
    int priority;
    int reserved[6]; /* Other thread descriptor fields. */
} ThreadConfig;
typedef struct {
    unsigned read, write;
} Ring;

extern int D_00349500, D_003c9050;
extern char D_003c8c50[], program_global_pointer_base[];
extern Ring D_003c9058;
extern void kernel_thread_request_server(void *);
extern int CreateSema(Semaphore *), DeleteSema(int);
extern int CreateThread(ThreadConfig *), StartThread(int, void *);
extern int GetThreadId(void), ChangeThreadPriority(int, int);

int InitThread(void)
{
    ThreadConfig thread;
    Semaphore semaphore;
    if (D_00349500 > 0)
        return -1;
    semaphore.init = 0;
    semaphore.max = 255;
    D_003c9050 = CreateSema(&semaphore);
    if (D_003c9050 < 0)
        return -1;
    thread.entry = kernel_thread_request_server;
    thread.stack = D_003c8c50;
    thread.stack_size = 1024;
    thread.global_pointer = program_global_pointer_base;
    thread.priority = 0;
    D_00349500 = CreateThread(&thread);
    if (D_00349500 < 0) {
        DeleteSema(D_003c9050);
        return -1;
    }
    D_003c9058.read = 0;
    D_003c9058.write = 0;
    StartThread(D_00349500, &D_003c9058);
    ChangeThreadPriority(GetThreadId(), 1);
    return D_00349500;
}

