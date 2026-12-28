/* Library start-up: counts callers and sets up threads on the first call. Names are provisional. */
typedef struct {
    int first, second, third, fourth, priority, fifth, sixth;
} Priorities;
typedef struct {
    int reserved0[6];
    int currentPriority;
    int reserved1[5];
} ThreadStatus;

extern const char *volatile D_0036fbb0; /* Version text, read once so the linker keeps it. */
extern int D_0036fbb4, D_0036fbb8, D_00376ca8;
extern volatile int D_0036fc34; /* Thread ID, read again after it is stored. */
extern Priorities D_0036fbc0;
extern void svm_init(void);
extern void svm_set_lock_callback(void (*)(void), int), svm_set_unlock_callback(void (*)(void), int);
extern void adxm_lock(void), adxm_unlock(void), adxm_goto_server5_border(void), adxm_goto_server6_border(void);
extern int GetThreadId(void), ReferThreadStatus(int, ThreadStatus *), ChangeThreadPriority(int, int);
extern void adxm_create_lock_thread(void), adxm_create_usr_vsync_thread(void), adxm_create_vsync_thread(void), adxm_create_server5_thread(void), adxm_create_server6_thread(void);
extern void svm_set_type_callback(int, void (*)(void), int);

void adxm_setup_all_threads(Priorities *settings)
{
    ThreadStatus status;

    (void)D_0036fbb0;
    if (D_0036fbb4 == 0) {
        svm_init();
        svm_set_lock_callback(adxm_lock, 0);
        svm_set_unlock_callback(adxm_unlock, 0);
        if (settings == 0) {
            D_0036fbc0.priority = 24;
            D_0036fbc0.first = 1;
            D_0036fbc0.second = 8;
            D_0036fbc0.third = 15;
            D_0036fbc0.fourth = 16;
            D_0036fbc0.fifth = 25;
            D_0036fbc0.sixth = 26;
        } else {
            D_0036fbc0.priority = settings->priority;
            D_0036fbc0.first = settings->first;
            D_0036fbc0.second = settings->second;
            D_0036fbc0.third = settings->third;
            D_0036fbc0.fourth = settings->fourth;
            D_0036fbc0.fifth = settings->fifth;
            D_0036fbc0.sixth = settings->sixth;
        }
        D_0036fc34 = GetThreadId();
        ReferThreadStatus(D_0036fc34, &status);
        D_00376ca8 = status.currentPriority;
        adxm_create_lock_thread();
        adxm_create_usr_vsync_thread();
        adxm_create_vsync_thread();
        adxm_create_server5_thread();
        adxm_create_server6_thread();
        ChangeThreadPriority(D_0036fc34, D_0036fbc0.priority);
        svm_set_type_callback(5, adxm_goto_server5_border, 0);
        svm_set_type_callback(6, adxm_goto_server6_border, 0);
        D_0036fbb8 = 1;
    }
    D_0036fbb4++;
}
