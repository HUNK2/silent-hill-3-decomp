typedef struct {
    unsigned status;
    void (*entry)(void *);
    unsigned char *stack;
    unsigned stackSize;
    void *globalPointer;
    int initialPriority;
    unsigned attributes[6];
} ThreadOptions;

extern void adxm_server6_thread_main(void *);
extern unsigned char D_00374ca0[], program_global_pointer_base[];
extern int D_00376ca8, D_0036fbd8;
extern volatile int D_0036fc3c, D_0036fc38;
extern int CreateThread(ThreadOptions *);
extern int StartThread(int, void *);
extern int ChangeThreadPriority(int, int);
extern int adxm_suspend_thread(int);

void adxm_create_server6_thread(void)
{
    ThreadOptions options;
    options.entry = adxm_server6_thread_main;
    options.stack = D_00374ca0;
    options.stackSize = 0x2000;
    options.initialPriority = D_00376ca8;
    options.globalPointer = program_global_pointer_base;
    D_0036fc3c = CreateThread(&options);
    (void)D_0036fc3c;
    StartThread(D_0036fc3c, 0);
    ChangeThreadPriority(D_0036fc3c, D_0036fbd8);
    adxm_suspend_thread(D_0036fc3c);
    (void)D_0036fc38;
}
