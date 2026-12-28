/* graphics/vblank_sync: 0x001304c0 to 0x001307b0. The grouping is well supported. */

#include "game/graphics/vblank_sync.h"
#include "game/graphics/dma_interrupt_sync.h"
#include "game/main/callback_queue.h"
#include "game/memory/thread_stacks.h"

typedef struct { int a,b,c,d; } S;
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Entry;
/* Worker callback. The indexed records and the embedded control block are opaque. */
typedef struct {
    unsigned char header[0x10];
    unsigned char control[0x420];
} Record;
/* Starts the two workers. The two pointer values are passed as physical addresses;
   they look like thread names, as in the other callers of thread_create_and_start. */
typedef struct {
    char *name[2];
} Names;
typedef struct {
    int handle;
    char state[0x42c];
} Record_1306c0;

extern void debug_printf(char *);
extern void callback_queue_run(void *);
extern int thread_create_and_start(void (*)(int), void *, void *, int, int, unsigned int);
extern S vblank_frame_counters[];
extern Entry vblank_frame_counters_alt[];
extern char vblank_wait_failure_text[];
extern Names vblank_thread_name_table;
extern int vblank_interrupt_cause_table[];

int vblank_count_tick(int i) { S *p=&vblank_frame_counters[i]; p->b++; p->c++; return 1; }

int vblank_wait_interrupt(int a0, int a1) {
    int ret = 0;
    if (intc_sync_wait(vblank_interrupt_cause_table[a0]) == 0) {
        debug_printf(vblank_wait_failure_text);
    }
    if (a1 != 0) {
        ret = 0;
    }
    return ret;
}

int vblank_wait_frame(int arg0, int arg1) {
    int r;
    Entry *e;
    e = &vblank_frame_counters_alt[arg0];
    if (e->unk4 != 0) {
        r = vblank_wait_interrupt(arg0, arg1);
    } else {
        r = vblank_wait_interrupt(arg0, arg1);
        r += vblank_wait_interrupt(arg0, arg1);
    }
    e->unkC++;
    e->unk0 = e->unk4;
    e->unk4 = 0;
    return r;
}

void vblank_wait_start(int arg0)
{
    vblank_wait_interrupt(0, arg0);
}

void vblank_wait_end(int arg0)
{
    vblank_wait_interrupt(1, arg0);
}

int vblank_wait(int arg0, int arg1) { return vblank_wait_interrupt(arg0, arg1); }

void vblank_count_start_tick(void)
{
    vblank_count_tick(0);
}

void vblank_wait_frame_start(int arg0)
{
    vblank_wait_frame(0, arg0);
}

/* Signature and global addresses provisional. */ int vblank_get_frame_ticks(void) { return *(int *)0x34efc0; }

void vblank_worker_thread(int index)
{
    extern Record vblank_workers[];
    Record *record = &vblank_workers[index];
    callback_queue_init(record->control, 1);
    for (;;) {
        vblank_wait(index, 0);
        callback_queue_run(record->control);
    }
}

/* The bounds check is inferred: it disappears for constant indices. */
static inline Record_1306c0 *getRecord(int index)
{
    extern Record_1306c0 vblank_workers[];
    if (index < 2)
        return &vblank_workers[index];
    return 0;
}
int vblank_start_threads(int first, int second)
{
    Names names = vblank_thread_name_table;
    Record_1306c0 *record;

    record = getRecord(0);
    record->handle = thread_create_and_start(vblank_worker_thread, (void *)0, (void *)thread_stack_get_address(5), thread_stack_get_size(5), first, (int)names.name[0] & 0x0fffffff);
    record = getRecord(1);
    record->handle = thread_create_and_start(vblank_worker_thread, (void *)1, (void *)thread_stack_get_address(6), thread_stack_get_size(6), second, (int)names.name[1] & 0x0fffffff);
    return 1;
}

unsigned char * vblank_get_callback_queue(int arg0)
{
    extern unsigned char vblank_workers[];
    return ((vblank_workers + ((unsigned)arg0 * 0x430)) + 16);
}
