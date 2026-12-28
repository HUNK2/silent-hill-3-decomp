typedef struct {
    unsigned status;
    void (*entry)(void *);
    unsigned char *stack;
    unsigned stackSize;
    void *globalPointer;
    int initialPriority;
    unsigned attributes[6];
} ThreadOptions;

extern void adxm_lock_thread_main(void *);
extern unsigned char D_0036fca0[], program_global_pointer_base[];
extern int D_00376ca8, D_0036fbc4;
extern volatile int D_0036fc28;
extern int CreateThread(ThreadOptions *);
extern int StartThread(int, void *);
extern int ChangeThreadPriority(int, int);
extern int adxm_suspend_thread(int);

void adxm_create_lock_thread(void)
{
    ThreadOptions options;
    options.entry = adxm_lock_thread_main;
    options.stack = D_0036fca0;
    options.stackSize = 0x1000;
    options.initialPriority = D_00376ca8;
    options.globalPointer = program_global_pointer_base;
    D_0036fc28 = CreateThread(&options);
    (void)D_0036fc28;
    StartThread(D_0036fc28, 0);
    if (D_0036fc28) {
        adxm_suspend_thread(D_0036fc28);
        (void)D_0036fc28;
    }
    ChangeThreadPriority(D_0036fc28, D_0036fbc4);
}
