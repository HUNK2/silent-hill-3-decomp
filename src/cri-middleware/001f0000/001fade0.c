typedef struct {
    int priority, workers, queueDepth, watcherPriority, servicePriority;
} Config;
typedef struct {
    char reserved[0x18];
    int priority;
    char tail[0x14];
} ThreadStatus;

typedef struct {
    int priority, workers, reserved, queueDepth, watcherPriority, servicePriority;
} Settings;

extern Settings D_0036fbc0[];
extern volatile int D_0036fbb0[], D_0036fbf4[], D_0036fc34[];
extern int D_0036fbb4, D_00376ca8;
extern void svm_init(void);
extern void adxm_lock(int), adxm_unlock(int), adxm_goto_server5_border(int);
extern void svm_set_lock_callback(void (*)(int), int), svm_set_unlock_callback(void (*)(int), int);
extern void svm_set_type_callback(int, void (*)(int), int);
extern int GetThreadId(void);
extern int ReferThreadStatus(int, ThreadStatus *);
extern int ChangeThreadPriority(int, int);
extern void adxm_create_lock_thread(void), adxm_create_vsync_thread(void), adxm_create_server5_thread(void);

void adxm_setup_threads(const Config *input)
{
    int users = D_0036fbb4;
    (void)D_0036fbb0[0];
    D_0036fbf4[0] = 0;
    if (!users) {
        ThreadStatus status;
        int thread;
        svm_init();
        svm_set_lock_callback(adxm_lock, 0);
        svm_set_unlock_callback(adxm_unlock, 0);
        if (!input) {
            volatile Settings *settings = D_0036fbc0;
            settings->servicePriority = 25;
            settings->watcherPriority = 24;
            settings->priority = 1;
            settings->workers = 8;
            settings->queueDepth = 16;
        } else {
            D_0036fbc0[0].watcherPriority = input->watcherPriority;
            D_0036fbc0[0].priority = input->priority;
            D_0036fbc0[0].workers = input->workers;
            D_0036fbc0[0].queueDepth = input->queueDepth;
            D_0036fbc0[0].servicePriority = input->servicePriority;
        }
        thread = GetThreadId();
        D_0036fc34[0] = thread;
        ReferThreadStatus(D_0036fc34[0], &status);
        D_00376ca8 = status.priority;
        adxm_create_lock_thread();
        adxm_create_vsync_thread();
        adxm_create_server5_thread();
        ChangeThreadPriority(D_0036fc34[0], D_0036fbc0[0].watcherPriority);
        svm_set_type_callback(5, adxm_goto_server5_border, 0);
    }
    ++D_0036fbb4;
}


