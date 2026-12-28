/* graphics/dma_server: 0x0019b5b0 to 0x0019bce0. The grouping is well supported. */

#include "game/graphics/dma_server.h"
#include "game/graphics/dma_interrupt_sync.h"
#include "game/main/command_queue.h"

typedef struct RegisterColumn RegisterColumn;

typedef struct {
    volatile int *reg;
    unsigned char pad4[0x18];
} Ch;
struct RegisterColumn {
    unsigned int *chcr;
    unsigned int skipped[6];
};
typedef struct {
    char pad00[0x08];
    int f08;
    char pad0c[0x14];
    int f20;
} Obj;
typedef struct {
    int f0;
    int f4;
    int f8;
    unsigned char padc[0x14];
    int f20;
    unsigned char pad24[0xC];
} Entry;
typedef struct {
    int f0;
    int f4;
} Info;
typedef struct { char pad[0x30]; } Entry_19b9b0;
typedef unsigned int quad __attribute__((mode(TI)));
typedef struct {
    int f0;
    int f4;
    void *f8;
    int fc;
    quad f10;
    char pad[0x10];
} Chan19b;
typedef struct {
    quad q0;
    quad q1;
} Desc19b;
typedef struct { char pad[0x480]; } Slot19;

extern void FlushCache(int);
extern int DIntr(void);
extern void EIntr(void);
extern int command_queue_start(void *, int, int, int, int, int, int);
typedef int (*Callback)();
extern int command_queue_begin(void *, Callback, int *);
extern void command_queue_add_argument(void *, quad);
extern int command_queue_end(void *, void *);
extern int command_queue_wait(unsigned char *, int, int);
extern int command_queue_compare_numbers(int, int);
extern void dma_channel_set_interrupt(int, int);
extern int dma_server_needs_cache_flush(Obj *a0);
extern Ch dma_channel_register_table_alt[];
extern RegisterColumn dma_channel_qwc_register_column[];
extern RegisterColumn dma_channel_tadr_register_column[];
extern Info dma_channel_direction_table[10];
extern Entry dma_server_channel_table_alt[10];

int dma_server_start_thread(int *arg0)
{
    int lVar1;
    int uVar2;

    uVar2 = 0;
    if ((*arg0 == 0) &&
          (lVar1 = command_queue_start((void *)arg0[2], arg0[3], arg0[4], arg0[5], arg0[6], arg0[7], arg0[1]), lVar1 != 0)) {
        uVar2 = 1;
        *arg0 = 1;
        arg0[8] = 0;
    }
    return uVar2;
}

void dma_channel_stop(int arg0) {
    int intr;
    volatile int dummy;
    volatile int mask;
    volatile int val;
    volatile int *reg;
    intr = DIntr();
    mask = *(volatile int *)0x1000F520;
    if ((mask & 0x10000) == 0) {
        *(volatile int *)0x1000F590 = mask | 0x10000;
    }
    reg = dma_channel_register_table_alt[arg0].reg;
    val = *reg;
    dummy = *(volatile int *)0x1000E000;
    *reg = val & ~0x100;
    *(volatile int *)0x1000F590 = mask & 0xFFFEFFFF;
    if (intr != 0) {
        EIntr();
    }
}

/* These are three pointer columns of the same seven-word register record. */
void dma_channel_start_chain(int channel, unsigned int address)
{
    extern volatile RegisterColumn dma_channel_register_table[];
    unsigned int segment;
    volatile unsigned int control;
    register unsigned int offset;
    register volatile RegisterColumn *control_reg;
    volatile unsigned int *result;
    unsigned int value;

    offset = channel * sizeof(RegisterColumn);
    control_reg = (volatile RegisterColumn *)((volatile char *)dma_channel_register_table + offset);
    control = *control_reg->chcr;
    control &= ~0xdu;
    control |= 0x105;
    segment = address & 0xf0000000u;
    if (segment == 0x70000000u) {
        address = (address & 0x0fffffffu) | 0x80000000u;
    } else if (segment != 0x10000000u) {
        address &= 0x0fffffffu;
    }
    *((RegisterColumn *)((char *)dma_channel_tadr_register_column + offset))->chcr = address;
    *((RegisterColumn *)((char *)dma_channel_qwc_register_column + offset))->chcr = 0;
    result = control_reg->chcr;
    value = control;
    *result = value;
}

void dma_channel_run_chain(int arg0,int arg1)
{
    dma_channel_lock(arg0);
    dma_channel_clear_done(arg0);
    dma_channel_start_chain(arg0,arg1);
    dma_channel_wait_done(arg0);
    dma_channel_unlock(arg0);
}

int dma_server_needs_cache_flush(Obj *a0) {
    int ret = 0;
    int v = command_queue_get_running_number((void *)a0->f08);
    if (command_queue_compare_numbers(v, a0->f20) > 0) {
        ret = 1;
    }
    return ret;
}

void dma_server_mark_cache_flushed(void)
{
    unsigned int i, slot;
    Entry *entry;

    for (i = 0; i < 10; i++) {
        entry = &dma_server_channel_table_alt[slot = i];
        if (entry->f0 != 0 && dma_channel_direction_table[i].f4 != 0)
            entry->f20 = command_queue_get_last_number((void *)entry->f8);
    }
}

int dma_server_flush_cache(int a0) {
    extern Entry_19b9b0 dma_server_channel_table[];
    int ret = 0;
    if (dma_server_needs_cache_flush((Obj *)(&dma_server_channel_table[a0])) != 0) {
        dma_server_mark_cache_flushed();
        FlushCache(0);
        ret = 1;
    }
    return ret;
}

void dma_server_run_command(int arg0, int arg1)
{
    dma_server_flush_cache(arg0);
    dma_channel_run_chain(arg0, arg1);
}

int dma_server_open(int s2, Desc19b *a1) {
    extern Chan19b dma_server_channel_table[];
    extern char dma_server_command_queues[];
    extern RegisterColumn dma_channel_register_table[];
    int s0 = 0;
    Chan19b *s1 = &dma_server_channel_table[s2];
    *(Desc19b *)s1 = *a1;
    s1->f0 = 0;
    if (s1->f8 == 0) {
        s1->f8 = dma_server_command_queues + s2 * 0x480;
    }
    dma_channel_stop(s2);
    dma_channel_set_interrupt(s2, 1);
    *dma_channel_register_table[s2].chcr = 0x40;
    if (dma_channel_sync_open(s2) != 0 && dma_server_start_thread((int *)s1) != 0) {
        s0 = 1;
    }
    return s0;
}

int dma_server_is_running(int index)
{
    extern unsigned char dma_server_channel_table[];
    int result = index * 3;
    int value = *(int *)(dma_server_channel_table + (index = result * 16));
    result = 0;
    if (value)
        result = 1;
    return result;
}

void dma_server_begin_command(int arg0, Callback handler)
{
    extern unsigned char dma_server_command_queues[];
    command_queue_begin((dma_server_command_queues + ((unsigned)arg0 * 0x480)), handler, 0);
}

void dma_server_add_argument(int arg0, quad arg1)
{
    extern unsigned char dma_server_command_queues[];
    command_queue_add_argument((dma_server_command_queues + ((unsigned)arg0 * 0x480)), arg1);
}

void dma_server_end_command(int arg0, char *arg1)
{
    extern unsigned char dma_server_command_queues[];
    command_queue_end((dma_server_command_queues + ((unsigned)arg0 * 0x480)), (void *)arg1);
}

void dma_server_wait(int arg0, int arg1, int arg2)
{
    extern unsigned char dma_server_command_queues[];
    command_queue_wait((dma_server_command_queues + ((unsigned)arg0 * 0x480)), arg1, arg2);
}

int dma_server_queue_marker(int arg0)
{
    extern unsigned char dma_server_command_queues[];
    int lVar1;
    int iStack_4;

    lVar1 = (int)((int)arg0 * 0x480 + (int)dma_server_command_queues);
    command_queue_begin((void *)lVar1,0,0);
    command_queue_end((void *)lVar1,(void *)((int)(int)&iStack_4));
    return (int)iStack_4;
}

int dma_server_queue_packet(int a0, char *a1) {
    extern Slot19 dma_server_command_queues[];
    int ret;
    Slot19 *s2 = &dma_server_command_queues[a0];
    command_queue_begin(s2, (Callback)dma_server_run_command, 0);
    command_queue_add_argument(s2, (quad)(unsigned int)a0);
    command_queue_add_argument(s2, (quad)a1);
    command_queue_end(s2, &ret);
    return ret;
}

int dma_server_queue_wait_channel(int a0, int a1, unsigned int a2, unsigned int a3) {
    extern Slot19 dma_server_command_queues[];
    int ret;
    Slot19 *s0 = &dma_server_command_queues[a0];
    command_queue_begin(s0, (Callback)command_queue_wait, 0);
    command_queue_add_argument(s0, (quad)(unsigned int)&dma_server_command_queues[a1]);
    command_queue_add_argument(s0, (quad)a2);
    command_queue_add_argument(s0, (quad)a3);
    command_queue_end(s0, &ret);
    return ret;
}
