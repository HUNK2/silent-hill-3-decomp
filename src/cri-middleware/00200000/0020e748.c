/* Server callback table and per-type state are provisional. */
typedef struct {
    int (*callback)(void *);
    void *context;
} Hook;

extern Hook D_01f207e0[][4];
extern volatile int D_00387a50[];
extern int D_00387a30[];

int svm_exec_server_type(int type)
{
    volatile int *running = &D_00387a50[type];
    Hook *hook = D_01f207e0[type];
    int remaining;
    int result = 0;
    int active = 1;
    for (remaining = 3; remaining >= 0; --remaining, ++hook) {
        if (hook->callback != 0) {
            int value;
            *running = active;
            value = hook->callback(hook->context);
            *running = 0;
            result |= value;
        }
    }
    ++D_00387a30[type];
    return result;
}
