typedef struct {
    unsigned status;
    void (*entry)(void *);
    unsigned char *stack;
    unsigned stackSize;
    void *globalPointer;
    int initialPriority;
    unsigned attributes[6];
} ThreadOptions;

extern void adxm_vsync_thread_main(void *);
extern unsigned char D_00371ca0[], program_global_pointer_base[];
extern int D_00376ca8, D_0036fbcc;
extern volatile int D_0036fc30;
extern int CreateThread(ThreadOptions *);
extern int StartThread(int, void *);
extern int ChangeThreadPriority(int, int);

void adxm_create_vsync_thread(void)
{
    ThreadOptions options;
    options.entry = adxm_vsync_thread_main;
    options.stack = D_00371ca0;
    options.stackSize = 0x1000;
    options.initialPriority = D_00376ca8;
    options.globalPointer = program_global_pointer_base;
    D_0036fc30 = CreateThread(&options);
    (void)D_0036fc30;
    StartThread(D_0036fc30, 0);
    ChangeThreadPriority(D_0036fc30, D_0036fbcc);
}
