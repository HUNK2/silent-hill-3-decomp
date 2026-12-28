/* save/memory_card: 0x00192870 to 0x00193830. The grouping is well supported. */

#include "basic.h"
#include "game/save/memory_card.h"
#include "game/main/interrupt_wrappers.h"
#include "game/main/semaphore_thread_wrappers.h"

/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: mc_reset_port_slot @ 0x001928f0 (16 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Serpentine-27B v2.1 (Solo Best-of-6)
 * SHA256(.text): 06c217f8b5d1ddafb67f5e5a5a427b7f73864900b28f0bd4e577ed0685741d24
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct {
    char pad00[0x8c];
    int f8c;
    int f90;
    int f94;
    int f98;
    int f9c;
} Obj;
/* Slot and cursor fields are inferred from offsets and call arguments. */
typedef struct {
    int f0, f4, f8, fc;
} Slot;
typedef struct {
    Slot slots[4];
    int unknown;
} Group;
typedef struct {
    int group;
    int slot;
    int ready;
    int result;
} Cursor;
typedef struct {
    int unknown;
    Group groups[2];
    Cursor cursor;
} Object;
/* Unrecognized negative status values increment the retry counters. */
typedef struct {
    int handle, slot, command, status;
    unsigned char reserved[8];
    volatile int retries;
    int unknown, maxRetries;
} Control;
typedef struct {
    unsigned char fields[0x14];
    int mode;
    unsigned char reserved[0xc];
    volatile int count;
    int spare, maximum;
} State;
typedef struct {
    char pad00[0xa8];
    int fa8;
    int padac[2];
    int fb4;
    int padb8[2];
    int fc0;
    int fc4;
    int fc8;
} Obj_192ed0;
typedef struct {
    char pad00[0x8c];
    char f8c[8];
    int f94;
    int f98;
} Obj_193210;
struct S { int x[17]; };

extern int sceMcInit(void);
extern int sceMcGetSlotMax(int);
extern int sceMcOpen(int, int, int, int);
extern int sceMcMkdir(int, int, int);
extern int sceMcClose(int);
extern int sceMcSeek(int,int,int);
extern int sceMcRead(int,int,int);
extern int sceMcWrite(int,int,int);
extern int sceMcSync(int, void *, int);
extern int sceMcGetInfo(int, int, void *, void *, void *);
extern int sceMcGetDir(int, int, int, int, int, int);
extern int sceMcChdir(int, int, int, int);
extern int sceMcFormat(int, int);
extern int sceMcDelete(int, int, int);
extern int sceMcSetFileInfo(int, int, int, int, int);
extern int sceMcGetEntSpace(int, int, int);
extern int mc_on_retry_alarm();
extern int mc_request_get_slot_max(Obj *a0);
extern int mc_request_get_info(Object *object);
extern int mc_should_retry(Control *control);
extern int mc_is_request_pending(State *state);
extern unsigned short mc_retry_delay_table[];

void mc_wait_before_retry(int arg0,unsigned short arg1)
{
    int uVar1;

    uVar1 = alarm_set(arg1,(int)mc_on_retry_alarm,arg0);
    *(int *)((int)arg0 + 0xc4) = uVar1;
    semaphore_wait_event(*(int *)((int)arg0 + 0xc0));
}

/* Field types and callback signatures are inferred from register use. */

void mc_store_port_slot(unsigned char * object0, int arg1, int arg2)
{
    *(int *)(object0 + 0x8c) = arg1;
    *(int *)(object0 + 0x90) = arg2;
}

#define true 1
#define false 0
void mc_reset_port_slot ( s32* sp ) { sp[35] = -1; sp[36] = -1; }
#undef true
#undef false

int mc_request_get_slot_max(Obj *a0) {
    a0->f98 = sceMcGetSlotMax(a0->f8c);
    if (a0->f98 >= 0) {
        a0->f94 = 0x15;
        a0->f9c = a0->f98;
    }
    return a0->f98;
}

int mc_request_get_info(Object *object)
{
    Cursor *cursor = &object->cursor;
    int group = cursor->group;
    int index = cursor->slot;
    Slot *slot = &object->groups[group].slots[index];

    object->cursor.result = sceMcGetInfo(group, index, &slot->f4, &slot->f8, &slot->fc);
    if (cursor->result == 0)
        cursor->ready = 1;
    return cursor->result;
}

int mc_request_set_file_info(int arg0,int arg1,int arg2,int arg3)
{
    int uVar1;

    uVar1 = sceMcSetFileInfo(*(int *)(arg0 + 0x8c),*(int *)(arg0 + 0x90),arg1,
                                              arg2,arg3);
    *(int *)(arg0 + 0x98) = uVar1;
    if (*(int *)(arg0 + 0x98) == 0) {
        *(int *)(arg0 + 0x94) = 0xe;
    }
    return *(int *)(arg0 + 0x98);
}

int mc_request_get_entry_space(unsigned char * object0, int arg1)
{
    int value0;
    int value1;
    int result2;
    int value4;
    int value5;

    value0 = *(int *)(object0 + 0x90);
    value1 = *(int *)(object0 + 0x8c);
    result2 = sceMcGetEntSpace(value1, value0, arg1);
    *(int *)(object0 + 0x98) = result2;
    value4 = *(int *)(object0 + 0x98);
    if (value4 == 0) {
        *(int *)(object0 + 0x94) = 18;
    }
    value5 = *(int *)(object0 + 0x98);
    return value5;
}

int mc_request_delete(unsigned char * object0, int arg1)
{
    int value0;
    int value1;
    int result2;
    int value4;
    int value5;

    value0 = *(int *)(object0 + 0x90);
    value1 = *(int *)(object0 + 0x8c);
    result2 = sceMcDelete(value1, value0, arg1);
    *(int *)(object0 + 0x98) = result2;
    value4 = *(int *)(object0 + 0x98);
    if (value4 == 0) {
        *(int *)(object0 + 0x94) = 15;
    }
    value5 = *(int *)(object0 + 0x98);
    return value5;
}

int
mc_request_get_dir(int arg0,int arg1,int arg2,int arg3,int arg4
                        )
{
    int uVar1;

    uVar1 = sceMcGetDir(*(int *)(arg0 + 0x8c),*(int *)(arg0 + 0x90),arg1,
                                              arg2,arg3,arg4);
    *(int *)(arg0 + 0x98) = uVar1;
    if (*(int *)(arg0 + 0x98) == 0) {
        *(int *)(arg0 + 0x94) = 0xd;
    }
    return *(int *)(arg0 + 0x98);
}

int mc_request_change_dir(int arg0,int arg1,int arg2)
{
    int uVar1;

    uVar1 = sceMcChdir(*(int *)(arg0 + 0x8c),*(int *)(arg0 + 0x90),arg1,
                                              arg2);
    *(int *)(arg0 + 0x98) = uVar1;
    if (*(int *)(arg0 + 0x98) == 0) {
        *(int *)(arg0 + 0x94) = 0xc;
    }
    return *(int *)(arg0 + 0x98);
}

int mc_request_make_dir(unsigned char * object0, int arg1)
{
    int value0;
    int value1;
    int result2;
    int value4;
    int value5;

    value0 = *(int *)(object0 + 0x90);
    value1 = *(int *)(object0 + 0x8c);
    result2 = sceMcMkdir(value1, value0, arg1);
    *(int *)(object0 + 0x98) = result2;
    value4 = *(int *)(object0 + 0x98);
    if (value4 == 0) {
        *(int *)(object0 + 0x94) = 11;
    }
    value5 = *(int *)(object0 + 0x98);
    return value5;
}

int mc_request_open(int arg0,int arg1,int arg2)
{
    int uVar1;

    uVar1 = sceMcOpen(*(int *)(arg0 + 0x8c),*(int *)(arg0 + 0x90),arg1,
                                              arg2);
    *(int *)(arg0 + 0x98) = uVar1;
    if (*(int *)(arg0 + 0x98) == 0) {
        *(int *)(arg0 + 0x94) = 2;
    }
    return *(int *)(arg0 + 0x98);
}

int mc_request_close(unsigned char * object0, int arg1)
{
    int result0;
    int value2;
    int value3;

    result0 = sceMcClose(arg1);
    *(int *)(object0 + 0x98) = result0;
    value2 = *(int *)(object0 + 0x98);
    if (value2 == 0) {
        *(int *)(object0 + 0x94) = 3;
    }
    value3 = *(int *)(object0 + 0x98);
    return value3;
}

int mc_request_read(volatile int *p,int a,int b,int c)
{
    p[0x98/4]=sceMcRead(a,b,c);
    if(!p[0x98/4]) p[0x94/4]=0x5;
    return p[0x98/4];
}

int mc_request_write(volatile int *p,int a,int b,int c)
{
    p[0x98/4]=sceMcWrite(a,b,c);
    if(!p[0x98/4]) p[0x94/4]=0x6;
    return p[0x98/4];
}

int mc_request_seek(volatile int *p,int a,int b,int c)
{
    p[0x98/4]=sceMcSeek(a,b,c);
    if(!p[0x98/4]) p[0x94/4]=0x4;
    return p[0x98/4];
}

int mc_request_format(unsigned char * object0)
{
    int value0;
    int value1;
    int result2;
    int value4;
    int value5;

    value0 = *(int *)(object0 + 0x90);
    value1 = *(int *)(object0 + 0x8c);
    result2 = sceMcFormat(value1, value0);
    *(int *)(object0 + 0x98) = result2;
    value4 = *(int *)(object0 + 0x98);
    if (value4 == 0) {
        *(int *)(object0 + 0x94) = 16;
    }
    value5 = *(int *)(object0 + 0x98);
    return value5;
}

int mc_poll_request(int arg0)
{
    int uVar1;
    unsigned char auStack_4 [4];

    uVar1 = sceMcSync(*(int *)(arg0 + 0xbc),auStack_4,arg0 + 0x9c);
    *(int *)(arg0 + 0xa0) = uVar1;
    return *(int *)(arg0 + 0xa0);
}

int mc_should_retry(Control *control)
{
    int status = control->status;
    int result = 1;

    switch (status) {
    case -200:
    case -100:
    case -210:
        break;
    default:
        if (status < 0) {
            if (status > -100 || status <= -1) {
                int count;
                control->retries++;
                count = control->retries;
                if (control->maxRetries < count)
                    control->maxRetries = count;
            }
        } else {
            control->retries = 0;
            result = 0;
        }
        break;
    }
    return result;
}

int mc_is_request_pending(State *state)
{
    int mode = state->mode;
    int result = 1;
    if (mode == -1)
        goto done;
    switch (mode) {
    case 1:
        state->count = 0;
        result = 0;
        break;
    case 0:
        ++state->count;
        mode = state->count;
        if (state->maximum < mode)
            state->maximum = mode;
        break;
    default:
        break;
    }
done:
    return result;
}

int mc_init(Obj_192ed0 *a0)
{
    int one = 1;
    int invalid = -1;
    int result = 0;
    switch (sceMcInit()) {
    case 0:
        a0->fc8 = one;
        a0->fa8 = invalid;
        a0->fb4 = invalid;
        a0->fc0 = semaphore_create_counted(0, one);
        result = one;
        a0->fc4 = invalid;
        break;
    default:
        goto done;
    }
done:
    return result;
}

/* Field types and callback signatures are inferred from register use. */

void mc_set_unread_words(unsigned char * object0, int arg1, int arg2)
{
    *(int *)(object0 + 0xa8) = arg1;
    *(int *)(object0 + 0xb4) = arg2;
}

 void mc_set_port_slot(char *x, int arg1, int arg2) {
    mc_store_port_slot((unsigned char *)x, arg1, arg2); }

 void mc_clear_port_slot(char *x) {
    mc_reset_port_slot((s32 *)x); }

int mc_get_slot_max(int *p)
{
     mc_request_get_slot_max((Obj *)p);
    while (mc_should_retry((Control *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_request_get_slot_max((Obj *)p);
    }
    return p[0x98/4];
}

int mc_get_info(int *p)
{
     mc_request_get_info((Object *)p);
    while (mc_should_retry((Control *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_request_get_info((Object *)p);
    }
    return p[0x98/4];
}

int mc_set_file_info(int *p, int arg1, int arg2, int arg3)
{
     mc_request_set_file_info((int)p, arg1, arg2, arg3);
    while (mc_should_retry((Control *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_request_set_file_info((int)p, arg1, arg2, arg3);
    }
    return p[0x98/4];
}

int mc_get_entry_space(int *p, int arg1)
{
     mc_request_get_entry_space((unsigned char *)p, arg1);
    while (mc_should_retry((Control *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_request_get_entry_space((unsigned char *)p, arg1);
    }
    return p[0x98/4];
}

int mc_delete(int *p, int arg1)
{
     mc_request_delete((unsigned char *)p, arg1);
    while (mc_should_retry((Control *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_request_delete((unsigned char *)p, arg1);
    }
    return p[0x98/4];
}

int mc_get_dir(Obj_193210 *a0, int a1, int a2, int a3, int t0) {
    mc_request_get_dir((int)a0, a1, a2, a3, t0);
    while (mc_should_retry((Control *)a0->f8c) != 0) {
        mc_wait_before_retry((int)a0, mc_retry_delay_table[a0->f94]);
        mc_request_get_dir((int)a0, a1, a2, a3, t0);
    }
    return a0->f98;
}

int mc_change_dir(Obj_193210 *a0, int a1, char *a2) {
    mc_request_change_dir((int)a0, a1, (int)a2);
    while (mc_should_retry((Control *)a0->f8c) != 0) {
        mc_wait_before_retry((int)a0, mc_retry_delay_table[a0->f94]);
        mc_request_change_dir((int)a0, a1, (int)a2);
    }
    return a0->f98;
}

int mc_make_dir(int *p, int arg1)
{
     mc_request_make_dir((unsigned char *)p, arg1);
    while (mc_should_retry((Control *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_request_make_dir((unsigned char *)p, arg1);
    }
    return p[0x98/4];
}

int mc_open(Obj_193210 *a0, int a1, int a2) {
    mc_request_open((int)a0, a1, a2);
    while (mc_should_retry((Control *)a0->f8c) != 0) {
        mc_wait_before_retry((int)a0, mc_retry_delay_table[a0->f94]);
        mc_request_open((int)a0, a1, a2);
    }
    return a0->f98;
}

int mc_close(int *p, int arg1)
{
     mc_request_close((unsigned char *)p, arg1);
    while (mc_should_retry((Control *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_request_close((unsigned char *)p, arg1);
    }
    return p[0x98/4];
}

int mc_read(int *p, int arg1, int arg2, int arg3)
{
     mc_request_read(p, arg1, arg2, arg3);
    while (mc_should_retry((Control *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_request_read(p, arg1, arg2, arg3);
    }
    return p[0x98/4];
}

int mc_write(int *p, int arg1, int arg2, int arg3)
{
     mc_request_write(p, arg1, arg2, arg3);
    while (mc_should_retry((Control *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_request_write(p, arg1, arg2, arg3);
    }
    return p[0x98/4];
}

int mc_seek(int *p, int arg1, int arg2, int arg3)
{
     mc_request_seek(p, arg1, arg2, arg3);
    while (mc_should_retry((Control *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_request_seek(p, arg1, arg2, arg3);
    }
    return p[0x98/4];
}

int mc_format(int *p)
{
     mc_request_format((unsigned char *)p);
    while (mc_should_retry((Control *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_request_format((unsigned char *)p);
    }
    return p[0x98/4];
}

int mc_wait_request(int *p)
{
     mc_poll_request((int)p);
    while (mc_is_request_pending((State *)(p+0x8c/4))) {
        mc_wait_before_retry((int)p,mc_retry_delay_table[p[0x94/4]]);
        mc_poll_request((int)p);
    }
    return p[0xa0/4];
}

 int *mc_get_port_info(struct S *p, int i) { return &p[i].x[1]; }

 int *mc_get_slot_info(struct S *p,int i,int j) { return (int *)((char *)&p[i]+j*16+4); }

/* Signature provisional. */ char *mc_get_target_slot(char *p) { return p + 0x8c; }
