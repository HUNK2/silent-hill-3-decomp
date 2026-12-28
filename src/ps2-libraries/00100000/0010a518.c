typedef struct {
    unsigned attributes;
    void (*entry)(void);
    void *stack;
    int stack_size;
    void *global_pointer;
    int priority;
} ThreadConfig;

extern int D_0034ac14, D_003ce450;
extern char D_003ce458[], program_global_pointer_base[];
extern ThreadConfig D_003ce488;
extern int GetThreadId(void);
extern int ReferThreadStatus(int, void *);
extern int CreateThread(ThreadConfig *);
extern int StartThread(int, void *);
extern int ChangeThreadPriority(int, int);
extern void scecd_callback_thread(void);

int sceCdInitEeCB(int priority, void *stack, int stack_size)
{
    int created = 1;
    if (D_0034ac14 == 0) {
        D_003ce450 = GetThreadId();
        ReferThreadStatus(D_003ce450, D_003ce458);
        D_003ce488.stack_size = stack_size;
        D_003ce488.global_pointer = program_global_pointer_base;
        D_003ce488.entry = scecd_callback_thread;
        D_003ce488.stack = stack;
        D_003ce488.priority = priority;
        D_0034ac14 = CreateThread(&D_003ce488);
        StartThread(D_0034ac14, 0);
    } else {
        ChangeThreadPriority(D_0034ac14, priority);
        created = 0;
    }
    return created;
}
