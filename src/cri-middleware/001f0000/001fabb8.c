/* Create and start the worker thread, then apply the configured priority. */
typedef struct {
    unsigned int status;
    void (*entry)(void *);
    unsigned char *stack;
    unsigned int stackSize;
    void *globalPointer;
    int initialPriority;
    unsigned int attributes[6];
} ThreadOptions;

extern void adxm_server5_thread_main(void *);
extern unsigned char D_00372ca0[], program_global_pointer_base[];
extern int D_00376ca8, D_0036fbd4;
extern volatile int D_0036fc38;
extern int CreateThread(ThreadOptions *);
extern int StartThread(int, void *);
extern int ChangeThreadPriority(int, int);
extern int adxm_suspend_thread(int);

void adxm_create_server5_thread(void)
{
    ThreadOptions options;
    options.entry = adxm_server5_thread_main;
    options.stack = D_00372ca0;
    options.stackSize = 0x2000;
    options.initialPriority = D_00376ca8;
    options.globalPointer = program_global_pointer_base;
    D_0036fc38 = CreateThread(&options);
    (void)D_0036fc38;
    StartThread(D_0036fc38, 0);
    ChangeThreadPriority(D_0036fc38, D_0036fbd4);
    adxm_suspend_thread(D_0036fc38);
    (void)D_0036fc38;
}
