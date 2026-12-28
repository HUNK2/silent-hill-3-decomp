/* main/semaphore_thread_wrappers: 0x001dbf00 to 0x001dc3e0. The grouping is well supported. */

#include "vector.h"
#include "game/main/semaphore_thread_wrappers.h"

typedef struct { float width, height; } Extent;
typedef struct { Vec4 direction; Extent extent; } Emitter;
/* Check a semaphore's count before signaling it. Tail fields are opaque. */
typedef struct { int count, maxCount, initial, waiters; unsigned attr, option; } Status;
/* Create the object and post the initializer's pending count. */
typedef struct { int data[3], count; int reserved[4]; } Info;
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
} S;

extern int CreateThread(int);
extern int DeleteThread(int);
extern int StartThread(int, int);
extern int TerminateThread(int);
extern int ChangeThreadPriority(int, int);
extern int RotateThreadReadyQueue(int);
extern int GetThreadId(void);
extern int ReferThreadStatus(int);
extern int SleepThread(void);
extern int WakeupThread(int);
extern int CreateSema(const void *);
extern int DeleteSema(int);
extern int SignalSema(int);
extern int iSignalSema(int);
extern int WaitSema(int);
extern int PollSema(int);
extern int ReferSemaStatus(int);
extern int iReferSemaStatus(int);
static void semaphore_make_params(Emitter *out, int code, int flags);
extern int thread_create(char *x);
extern int thread_start(int thread, char *argument);
extern int program_global_pointer_base;
extern Emitter semaphore_params_template[];
extern S thread_params_template;

/* The meanings of the two packed direction words are provisional. */
static void semaphore_make_params(Emitter *out, int code, int flags)
{
    *out = semaphore_params_template[0];
    ((int *)&out->direction)[2] = code;
    ((int *)&out->direction)[1] = flags;
}

 int semaphore_kernel_create(const void *parameters) { return CreateSema(parameters); }

 int semaphore_kernel_delete(int x) { return DeleteSema(x); }

 int semaphore_kernel_poll(int x) { return PollSema(x); }

 int semaphore_kernel_wait(int x) { return WaitSema(x); }

 int semaphore_kernel_isignal(int x) { return iSignalSema(x); }

int semaphore_signal_if_not_full(int id)
{
    Status status;
    int result = semaphore_get_status(id, &status);
    id = result;
    if (id != -1) {
        if (status.count < status.maxCount)
            id = SignalSema(id);
        else
            id = -1;
    }
    return id;
}

int semaphore_isignal_if_not_full(int id)
{
    Status status;
    int result = semaphore_get_status_from_interrupt((void *)id, &status);
    id = result;
    if (id != -1) {
        if (status.count < status.maxCount)
            id = iSignalSema(id);
        else
            id = -1;
    }
    return id;
}

int semaphore_drain(int arg0)
{
    int lVar1;

    do {
        lVar1 = semaphore_kernel_poll(arg0);
    } while (lVar1 != -1);
    return arg0;
}

int semaphore_reset_and_wait(int arg0)
{
    semaphore_drain(arg0);
    return semaphore_kernel_wait(arg0);
}

int semaphore_release_waiters(const void *desc)
{
    Info info;
    int index;
    int handle;

    if ((handle = semaphore_get_status_from_interrupt((void *)desc, &info)) != -1) {
        index = 0;
        while (index < info.count) {
            semaphore_kernel_isignal(handle);
            ++index;
        }
    }
    return handle;
}

 int semaphore_get_status(int x, void *unused2) { return ReferSemaStatus(x); }

 int semaphore_get_status_from_interrupt(char *x, void *unused2) { return iReferSemaStatus((int)x); }

int semaphore_create(void)
{
    unsigned char auStack_20 [32];

    semaphore_make_params((Emitter *)auStack_20,1,1);
    return semaphore_kernel_create(auStack_20);
}

 int semaphore_destroy_mutex(int x) { return semaphore_kernel_delete(x); }

 int semaphore_lock(int x) { return semaphore_kernel_wait(x); }

 int semaphore_unlock(int x) { return semaphore_signal_if_not_full(x); }

 int semaphore_create_from_params(char *x) { return semaphore_kernel_create(x); }

int semaphore_create_counted(int arg0,int arg1)
{
    unsigned char auStack_20 [32];

    semaphore_make_params((Emitter *)auStack_20,arg0,arg1);
    return semaphore_kernel_create(auStack_20);
}

 int semaphore_delete(int x) { return semaphore_kernel_delete(x); }

 int semaphore_poll(int x) { return semaphore_kernel_poll(x); }

 int semaphore_wait_event(int x) { return semaphore_kernel_wait(x); }

 int semaphore_isignal(int x) { return semaphore_kernel_isignal(x); }

 int semaphore_signal(int x) { return semaphore_signal_if_not_full(x); }

 int semaphore_isignal_bounded(int x) { return semaphore_isignal_if_not_full(x); }

 int semaphore_wait_new_signal(int x) {
    return semaphore_reset_and_wait(x); }

 int semaphore_release_all_waiters(int x) { return semaphore_release_waiters((const void *)x); }

 int thread_create(char *x) { return CreateThread((int)x); }

int thread_create_and_start(void *entry, void *argument, void *stack, int stackSize, int priority, unsigned option) {
    S s = thread_params_template;
    int r;
    s.unk4 = (int)entry;
    s.unk8 = (int)stack;
    s.unkC = stackSize;
    s.unk10 = (int)&program_global_pointer_base;
    s.unk14 = priority;
    s.unk20 = option;
    if ((r = thread_create((void *)((int)&s))) != -1) {
        thread_start(r, argument);
    }
    return r;
}

 int thread_terminate(int x) { return TerminateThread(x); }

 int thread_delete(int x) { return DeleteThread(x); }

int thread_terminate_and_delete(int arg0)
{
    int lVar1;
    int uVar2;

    uVar2 = -1;
    lVar1 = thread_terminate(arg0);
    if (lVar1 != -1) {
        uVar2 = thread_delete(arg0);
    }
    return uVar2;
}

 int thread_get_status(int x, void *unused2) { return ReferThreadStatus(x); }

 int thread_start(int thread, char *argument) { return StartThread(thread, (int)argument); }

 int thread_sleep(void) { return SleepThread(); }

 int thread_wakeup(int x) { return WakeupThread(x); }

 int thread_get_id(void) { return GetThreadId(); }

 int thread_change_priority(int thread, int priority) { return ChangeThreadPriority(thread, priority); }

 int thread_rotate_ready_queue(int x) { return RotateThreadReadyQueue(x); }
