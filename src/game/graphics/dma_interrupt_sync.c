/* graphics/dma_interrupt_sync: 0x001db4a0 to 0x001dbb70. The grouping is likely. */

#include "vector.h"
#include "game/graphics/dma_interrupt_sync.h"
#include "game/main/semaphore_thread_wrappers.h"

typedef struct Obj Obj;

struct Obj {
    int result;
    int handle;
    int f8;
};

extern char dma_sync_interrupt_handler[];
extern int dma_sync_open(void *a0, Obj *a1);
extern int interrupt_sync_handler(int, Obj *);
extern int interrupt_sync_open(int index, int mode, Obj *request);
extern int interrupt_add_handler(int, void *, void *, Obj *, int);
extern Vector dma_sync_record_initial_values;
extern Vector interrupt_sync_record_initial_values;
extern int (*interrupt_enable_functions[])(int);
extern int dma_sync_is_initialized;
extern int interrupt_sync_is_initialized;
extern Vector interrupt_sync_second_records[16];

int dma_sync_lock(int *p) { int r=0; if(semaphore_lock(p[1])!=-1) r=1; return r; }

int dma_sync_unlock(int *p) { int r=0; if(semaphore_unlock(p[1])!=-1) r=1; return r; }

int dma_sync_clear_done(int *p) { int r=0; if(semaphore_poll(p[2])!=-1) r=1; return r; }

int dma_sync_wait_done(int *p) { int r=0; if(semaphore_wait_event(p[2])!=-1) r=1; return r; }

int dma_sync_open(void *a0, Obj *a1) {
    int ret = 0;
    int id;
    if (a1->handle == -1 && a1->f8 == -1) {
        a1->handle = semaphore_create();
        a1->f8 = semaphore_create_counted(0, 1);
        if (a1->handle != -1 && a1->f8 != -1) {
            id = interrupt_add_handler(1, a0, dma_sync_interrupt_handler, a1, 0);
            if (id != -1) {
                dmac_enable((int)a0);
                a1->result = id;
                ret = 1;
            } else {
                semaphore_destroy_mutex(a1->handle);
                semaphore_delete(a1->f8);
                a1->handle = -1;
                a1->f8 = -1;
            }
        }
    } else {
        ret = 2;
    }
    return ret;
}

 int dma_sync_init(void) {
    extern Vector dma_channel_sync_records[10]; int ret=0; if (!dma_sync_is_initialized) { unsigned int i; for (i=0; i<10; i++) dma_channel_sync_records[i]=dma_sync_record_initial_values; dma_sync_is_initialized=1; ret=1; } return ret; }

int dma_channel_sync_open(int arg0)
{
    extern unsigned char dma_channel_sync_records[];
    return dma_sync_open((void *)arg0, (Obj *)((dma_channel_sync_records + ((unsigned)arg0 << 4))));
}

void dma_channel_lock(int arg0)
{
    extern unsigned char dma_channel_sync_records[];
    dma_sync_lock((int *)((dma_channel_sync_records + ((unsigned)arg0 << 4))));
}

void dma_channel_unlock(int arg0)
{
    extern unsigned char dma_channel_sync_records[];
    dma_sync_unlock((int *)((dma_channel_sync_records + ((unsigned)arg0 << 4))));
}

void dma_channel_clear_done(int arg0)
{
    extern unsigned char dma_channel_sync_records[];
    dma_sync_clear_done((int *)((dma_channel_sync_records + ((unsigned)arg0 << 4))));
}

void dma_channel_wait_done(int arg0)
{
    extern unsigned char dma_channel_sync_records[];
    dma_sync_wait_done((int *)((dma_channel_sync_records + ((unsigned)arg0 << 4))));
}

int interrupt_enable(int i,int arg) { return interrupt_enable_functions[i](arg); }

int interrupt_sync_wait(int *p) { int r=0; if(semaphore_wait_new_signal(p[1])!=-1) r=1; return r; }

int interrupt_sync_open(int index, int mode, Obj *request)
{
    int result = 0;
    int job;

    if (request->handle == -1) {
        request->handle = semaphore_create_counted(0, 0x100);
        if (request->handle != -1) {
            job = interrupt_add_handler(index, (void *)mode, interrupt_sync_handler, request, 0);
            if (job != -1) {
                interrupt_enable(index, mode);
                request->result = job;
                result = 1;
            } else {
                semaphore_delete(request->handle);
                request->handle = -1;
            }
        }
    } else {
        result = 2;
    }
    return result;
}

 int interrupt_sync_init(void) {
    extern Vector intc_sync_records[15]; int ret=0; if (!interrupt_sync_is_initialized) { unsigned int i; for (i=0; i<15; i++) intc_sync_records[i]=interrupt_sync_record_initial_values; for (i=0; i<16; i++) interrupt_sync_second_records[i]=interrupt_sync_record_initial_values; interrupt_sync_is_initialized=1; ret=1; } return ret; }

void intc_sync_open(int arg0)
{
    extern unsigned char intc_sync_records[];
    interrupt_sync_open(0, arg0, (Obj *)((intc_sync_records + ((unsigned)arg0 << 4))));
}

int intc_sync_wait(int arg0)
{
    extern unsigned char intc_sync_records[];
    return interrupt_sync_wait((int *)((intc_sync_records + ((unsigned)arg0 << 4))));
}

int intc_enable(int arg0)
{
    return interrupt_enable(0, arg0);
}

void dmac_enable(int arg0)
{
    interrupt_enable(1, arg0);
}
