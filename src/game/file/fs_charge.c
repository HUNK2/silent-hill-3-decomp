/* file/fs_charge: 0x002749f0 to 0x002788c0. The grouping is well supported. */

#include "game/file/fs_charge.h"
#include "game/file/fs_charge_request_table.h"
#include "game/main/thread_control_import.h"
#include "game/memory/block_copy.h"
#include "game/memory/cache_unit_table.h"
#include "game/memory/fs_charge_block_list.h"
#include "game/memory/memory_swap.h"
#include "game/unknown/unknown_00156bc0.h"

typedef struct Entry Entry;
typedef struct Root Root;
typedef struct Options Options;
typedef struct Queue Queue;
typedef struct State State;

typedef struct { int a,b,c,d; } S;
struct Root {
    char reserved00[0x4];
    int b;
    int c;
    int d;
    int e;
    char reserved14[0x8];
    int count;
    int (*read)(int, int, int, int, int);
    int context;
    void *table;
    void *spare;
    Options *entries;
    int dirty;
    int padding[3];
    void *catalog;
};
struct Entry {
    int words[14];
};
/* Varargs are read from 8-byte slots on the PS2. Pointers and lengths are provisional. */
typedef struct { int bytes; void *base; } Buffer;
/* Provisional callback layout. The format string labels ID, offset and size. */
typedef int (*Callback)(int, int, int, int, int);
/* Callback and trailing slots are consumed by 00275550.
   The count qualifier is provisional and reproduces the observed read order. */
typedef int (*Read)(int, int, int, int, int);
typedef int (*Transfer)(int, int, int, int *, int *, int *, unsigned char *);
/* --O0 from spills and unscheduled call slots. Names and queue layout are provisional. */
struct Options {
    int kind;
    int first;
    int second;
    int span;
    int mode;
    int scale;
    int flags;
    int count;
    int limit;
    int used;
    int busy;
    void *spare;
    int extra;
    void *queue;
};
/* The three callback arguments follow 00274320 and 00275730. It returns the propagated status. */
typedef struct { int prefix[8]; int a, b; void *c; } Object;
typedef int (*Callback_275840)(const Buffer *, int *, unsigned char *);
typedef int (*Compare)(const void *, const void *, unsigned char *);
/* Count records for this id whose stored offset maps back to the same slot. */
typedef struct {
    int kind, id;
    unsigned char *data;
    int size, priority, unknown[2], count, reserved[2], lock, rest[2];
    void *list;
} Entry_275ce0;
/* --O0 matches the spilled incoming arguments and unscheduled call slots.
   Resource, queue and type names are provisional. */
typedef struct Entry_2761d0 {
    int tag, type, index, work[4], count;
    int extra[2];
    void *table, *spare;
    struct Entry_2761d0 *entries;
    void *queue;
} Entry_2761d0;
struct Queue {
    int words[3];
};
typedef struct { int data[13]; int status; } Entry_277230;
typedef struct { int data[7]; int count; int reserved[3]; int status; Entry_277230 *entries; } Table;
/* Convert occupied 56-byte records to 48-byte output slots.
   Counters and field names are inferred from the two array strides. */
typedef struct {
    int kind, id;
    void *data;
    int size, key, state, ready, count, misc[2], lock, rest[2];
    int *list;
} Entry_277bd0;
typedef struct {
    int id;
    void *data;
    int size, key, state, ready, index;
    void *active;
    int bytes, inUse, queued, valid;
} Slot;
typedef struct { int limit, count; Slot *slots; } Output;
typedef struct {
    int state[6], unit, count, fields[4];
    Entry_277bd0 *records;
    int other[3];
    Output *output;
} Work_277bd0;
typedef struct Table_277e00 Table_277e00;
/* Three handles and the startup arguments are inferred from cleanup calls. */
struct State {
    void *buffer;
    int size;
    int thread;
    int first;
    int second;
    char reserved14[0x4];
    int unit;
    int count;
    Read read;
    int context;
    void *table;
    void *spare;
    Options *entries;
    int dirty;
    void *first_38;
    void *second_3c;
    void *third;
    void *fourth;
    int size_48;
    int required;
};
/* The pool supplies a base address and a nonzero element size. */
typedef struct { int state[10]; int *pool; int unknown[3]; int queue; } Work_2780a0;
typedef struct { int words[7]; } Block;
typedef struct { char pad[0x38]; int value; } S_278670;

extern int debug_printf(char *, ...);
extern void qsort(void *, int, int, int (*)(const void *, const void *));
extern long long multiply_int64(long long,long long);
extern int __divdi3(long long,long long);
extern int fs_charge_list_init(Queue *);
extern int fs_charge_block_init(Block *, char *, int);
extern int fs_charge_block_apply(void *, Callback_275840, ...);
extern int fs_charge_block_get_info(const void *, int *, int *, int *);
extern int fs_charge_list_add_from_head(void *, void *, Compare, ...);
extern int fs_charge_list_add_from_tail(void *, void *, Compare, ...);
extern int fs_charge_list_remove_from_head(void *,int,int,int,int,Compare,...);
extern int fs_charge_list_remove_from_tail(void *,int,int,int,int,Compare,...);
extern int fs_charge_debug_printf(int x,...);
extern int fs_charge_lock(S *p);
extern int fs_charge_unlock(S *p);
extern int fs_charge_wake_worker(Root *p);
extern int fs_charge_copy_block_to_unit(const Buffer *buf, int *fields, unsigned char *args);
extern int fs_charge_copy_unit_to_block(const Buffer *buf, int *fields, unsigned char *args);
extern int fs_charge_swap_unit_and_block(const Buffer *buf, int *fields, unsigned char *args);
extern int fs_charge_read_unit(Root *work, Options *record, int first, volatile int count);
extern int fs_charge_read_block_callback(const Buffer *input, int *output, unsigned char *args);
extern int fs_charge_read_block(Object *object, Options *options, int p, int q);
extern int fs_charge_entry_count_loaded(void **work, Entry_275ce0 *record);
extern void *fs_charge_entry_take_unit_block(void **work, Entry_275ce0 *record, int slot);
extern int fs_charge_entry_release_units(Entry_2761d0 *root, void *output, Entry_2761d0 *source, int *unmatched);
extern Entry *fs_charge_find_entry(int *p,int id);
extern int fs_charge_update_entries(Root *root);
extern int fs_charge_add_new_entries(Root *root);
extern int fs_charge_restore_blocks(Root *root);
extern Entry_277230 *fs_charge_find_block_donor(Table *p);
extern int fs_charge_pick_next_unit(Root *root, Options *entry, Options *spare, int *action, Options **target);
extern int fs_charge_start_next_read(Root *root);
extern int fs_charge_publish_status(Work_277bd0 *work);
extern int fs_charge_create_thread(State *state, void *buffer, int size, int priority);
extern int fs_charge_start_thread(State *p);
extern int fs_charge_is_request_valid(Work_2780a0 *work, int key, unsigned char *ptr, int bytes);
extern void *fs_charge_table_init(char *, int);
extern int fs_charge_table_add(void *, int, int, int, int, int, int);
extern int fs_charge_table_copy(void *, void *);
extern int fs_charge_table_get_count(void *);
extern void *cache_unit_table_init(int, int, void *, void *);
extern int cache_unit_table_get_info(const int *, int *, int *, unsigned char **);
extern int cache_unit_transfer_units(void *, int, int, int, int *, int *, int *, Transfer, ...);
extern int cache_unit_set_locked(int *, int, int, int, int);
extern const char fs_charge_lock_trace_text[];
extern char fs_charge_unit_read_trace_text[];
extern char fs_charge_block_read_trace_text[];
extern char fs_charge_unit_overlap_warning_text[];
extern char fs_charge_unit_duplicate_warning_text[];
extern char fs_charge_init_heading_text[];
extern char fs_charge_ctrl_format_text[];
extern char fs_charge_mctrl_format_text[];
extern char fs_charge_cctrl_format_text[];
extern char fs_charge_dctrl_format_text[];
extern char fs_charge_req0_format_text[];
extern char fs_charge_req1_format_text[];
extern char fs_charge_req2_format_text[];
extern char fs_charge_req3_format_text[];

#pragma optimization_level 0
void fs_charge_function_entry_hook(void)
{
    fs_charge_entry_hook_always_zero();
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_debug_printf(int x,...) { return 0; }
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_lock(S *p) { return thread_import_wait_sema(p->d); }
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_unlock(S *p) { return thread_import_signal_sema(p->d); }
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_wait_wake(int *p,int flag)
{
    if (flag) return thread_import_wait_sema(p[4]) >= 0;
    return thread_import_poll_sema(p[4]) >= 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_wake_worker(Root *p) {
     thread_import_poll_sema(p->e); return thread_import_signal_sema(p->e); }
#pragma optimization_level reset

/* Signature provisional. */ void fs_charge_hook_empty(void) {  }

#pragma optimization_level 0
int fs_charge_list_check(int *state)
{
    int a = state[0] > 0;
    int b = state[1] != 0;
    int c = state[2] != 0;
    int valid = ((c & (a & b)) == (c | (a | b)));

    if (valid) {
        fs_charge_hook_empty();
    } else {
        fs_charge_hook_empty();
    }
    return valid;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_list_check_empty(int *state)
{
    int a = state[0] > 0;
    int b = state[1] != 0;
    int c = state[2] != 0;
    int valid = ((c | (a | b)) == 0);

    if (!(c | (a | b))) {
        fs_charge_hook_empty();
    } else {
        fs_charge_hook_empty();
    }
    return valid;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_entry_update_lock(int **work, int *record, int lock)
{
    extern int fs_charge_debug_printf(const char *, ...);
    int result;
    int update = 0;
    int id;
    fs_charge_function_entry_hook();
    if (!lock) {
        if ((record[0] != 2 || !record[6]) && record[10] > 0)
            update = 1;
    } else {
        if (record[0] == 2 && record[6] && record[10] <= 0)
            update = 1;
    }
    if (update) {
        id = record[1];
        result = cache_unit_set_locked(work[10], record[2], id, record[3], lock);
        if (result > 0) {
            fs_charge_debug_printf(fs_charge_lock_trace_text, id, lock);
            record[10] = lock ? result : 0;
        }
    } else result = 0;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_update_locks(int *p,int flag)
{
    int i;
    Entry *e;
    int accepted;
    int count=p[7];
    Entry *list=*(Entry **)(p+12);
    accepted=0;
    fs_charge_function_entry_hook();
    for(i=0,e=list;i<count;i++,e++){
        if(0 < fs_charge_entry_update_lock((int **)p,(int *)e,flag!=0)) ++accepted;
    }
    return accepted;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_copy_block_to_unit(const Buffer *buf, int *fields, unsigned char *args)
{
    int count;
    int *first;
    int *second;
    void *data;
    fs_charge_function_entry_hook();
    data = *(void **)((args += 8) - 8);
    count = *(int *)((args += 8) - 8);
    first = *(int **)((args += 8) - 8);
    second = *(int **)((args += 8) - 8);

    if (buf->bytes < count) count = buf->bytes;
    memory_copy_block(data, buf->base, count);
    if (first) *first = fields[0];
    if (second) *second = fields[1];
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_copy_unit_to_block(const Buffer *buf, int *fields, unsigned char *args)
{
    int count;
    int *first;
    int *second;
    void *data;
    fs_charge_function_entry_hook();
    data = *(void **)((args += 8) - 8);
    count = *(int *)((args += 8) - 8);
    first = *(int **)((args += 8) - 8);
    second = *(int **)((args += 8) - 8);

    if (buf->bytes < count) count = buf->bytes;
    memory_copy_block(buf->base, data, count);
    if (first) fields[0] = *first;
    if (second) fields[1] = *second;
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_swap_unit_and_block(const Buffer *buf, int *fields, unsigned char *args)
{
    int count;
    int *first;
    int *second;
    void *data;
    fs_charge_function_entry_hook();
    data = *(void **)((args += 8) - 8);
    count = *(int *)((args += 8) - 8);
    first = *(int **)((args += 8) - 8);
    second = *(int **)((args += 8) - 8);

    if (buf->bytes < count) count = buf->bytes;
    memory_swap_block(buf->base, data, count);
    if (first) memory_swap_words(&fields[0], first, 1);
    if (second) memory_swap_words(&fields[1], second, 1);
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_restore_unit_callback(int unused,int a,int b,int *output,int *c,int *d,unsigned char *args)
{
    void *value;
    fs_charge_function_entry_hook();
    value=*(void **)((args += 8) - 8);
    if(output) *output=3;
    return fs_charge_block_apply(value,fs_charge_copy_block_to_unit,a,b,c,d);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_save_unit_callback(int unused,int a,int b,int *output,int *c,int *d,unsigned char *args)
{
    void *value;
    fs_charge_function_entry_hook();
    value=*(void **)((args += 8) - 8);
    if(output) *output=1;
    return fs_charge_block_apply(value,fs_charge_copy_unit_to_block,a,b,c,d);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_swap_unit_callback(int unused,int a,int b,int *output,int *c,int *d,unsigned char *args)
{
    void *value;
    fs_charge_function_entry_hook();
    value=*(void **)((args += 8) - 8);
    return fs_charge_block_apply(value,fs_charge_swap_unit_and_block,a,b,c,d);
}
#pragma optimization_level reset

#pragma optimization_level 0
int
fs_charge_discard_unit_callback(int arg0,int arg1,volatile int arg2,int *volatile arg3, int *arg4, int *arg5, unsigned char *args)
{
    fs_charge_function_entry_hook();
    if (arg3 != (int *)0x0) {
        *arg3 = 1;
    }
    return arg2;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_restore_unit(int *p,int value,int extra)
{
    fs_charge_function_entry_hook();
    return cache_unit_transfer_units((void *)p[10], 0, value, 1, 0, 0, 0, fs_charge_restore_unit_callback, extra);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_save_unit(int *p,int value,int extra)
{
    fs_charge_function_entry_hook();
    return cache_unit_transfer_units((void *)p[10], 0, value, 1, 0, 0, 0, fs_charge_save_unit_callback, extra);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_swap_unit(int *p,int value,int extra)
{
    fs_charge_function_entry_hook();
    return cache_unit_transfer_units((void *)p[10], 0, value, 1, 0, 0, 0, fs_charge_swap_unit_callback, extra);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_discard_unit(int *p,int value)
{
    fs_charge_function_entry_hook();
    return cache_unit_transfer_units((void *)p[10], 0, value, 1, 0, 0, 0, fs_charge_discard_unit_callback);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_read_unit_callback(int base, int end, int size, int *kind, int *number, int *position, unsigned char *args)
{
    extern int fs_charge_debug_printf(const char *, ...);
    int id, offset;
    int start = base, stop = end;
    int context;
    Callback callback;
    int result;

    fs_charge_function_entry_hook();
    context = *(int *)((args += 8) - 8);
    callback = *(Callback *)((args += 8) - 8);
    id = *(int *)((args += 8) - 8);
    offset = stop - start;
    fs_charge_debug_printf(fs_charge_unit_read_trace_text, id, offset, size, end);
    result = callback(context, id, offset, size, end);
    if (kind) *kind = 3;
    if (number) *number = id;
    if (position) *position = offset;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_read_unit(Root *work, Options *record, int first, volatile int count)
{
    int result;
    fs_charge_function_entry_hook();
    result = cache_unit_transfer_units(work->table, record->second, first, count, 0, 0, 0,
                         fs_charge_read_unit_callback, work->context, work->read, record->first);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_read_block_callback(const Buffer *input, int *output, unsigned char *args)
{
    extern int fs_charge_debug_printf(const char *, ...);
    int id, offset;
    int size, target;
    int context;
    Callback callback;
    int result;

    fs_charge_function_entry_hook();
    context = *(int *)((args += 8) - 8);
    callback = *(Callback *)((args += 8) - 8);
    id = *(int *)((args += 8) - 8);
    offset = *(int *)((args += 8) - 8);
    size = input->bytes;
    target = (int)input->base;
    fs_charge_debug_printf(fs_charge_block_read_trace_text, id, offset, size, target);
    result = callback(context, id, offset, size, target);
    output[0] = id;
    output[1] = offset;
    output[2] = result;
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_read_block(Object *object, Options *options, int p, int q)
{
    int offset, base, value;
    fs_charge_function_entry_hook();
    base = options->second;
    value = cache_unit_get_address(object->c, p);
    offset = value - base;
    return fs_charge_block_apply((void *)q, fs_charge_read_block_callback, object->b, object->a, options->first, offset);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_block_compare(const void *left, const void *right, unsigned char *args)
{
    int result;
    int a, b, c, d;
    fs_charge_function_entry_hook();
    if (!left || !right) return 0;
    fs_charge_block_get_info(left, &a, &c, 0);
    fs_charge_block_get_info(right, &b, &d, 0);
    if (a != b) result = a < b ? -1 : 1;
    else result = c == d ? 0 : (c < d ? -1 : 1);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_list_insert_sorted(void *p,int value)
{
    int result;
    fs_charge_function_entry_hook();
    result=fs_charge_list_add_from_head(p,(void *)value,fs_charge_block_compare);
    if(result<0){
        fs_charge_hook_empty();
    }
    fs_charge_list_check(p);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_list_insert_from_tail(void *p,int value)
{
    int result;
    fs_charge_function_entry_hook();
    result=fs_charge_list_add_from_tail(p,(void *)value,fs_charge_block_compare);
    if(result<0){
        fs_charge_hook_empty();
    }
    fs_charge_list_check(p);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_list_take(void *p,int flag,int value)
{
    Compare callback;
    fs_charge_function_entry_hook();
    if (!flag || !value) callback=0;
    else callback=fs_charge_block_compare;
    fs_charge_list_check(p);
    return fs_charge_list_remove_from_head(p,flag,value,0,0,callback);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_list_take_from_tail(void *p,int flag,int value)
{
    Compare callback;
    fs_charge_function_entry_hook();
    if (!flag || !value) callback=0;
    else callback=fs_charge_block_compare;
    fs_charge_list_check(p);
    return fs_charge_list_remove_from_tail(p,0,value,0,0,callback);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_list_insert_either_end(char *p, char *a, int flag)
{
    fs_charge_function_entry_hook();
    if (flag) return fs_charge_list_insert_sorted((void *)(int)p, (int)a);
    return fs_charge_list_insert_from_tail((void *)(int)p, (int)a);
}
#pragma optimization_level reset

#pragma optimization_level 0
void *fs_charge_list_take_either_end(char *p, char *a, char *b, int flag)
{
    fs_charge_function_entry_hook();
    if (flag) return (void *)(fs_charge_list_take((void *)(int)p, (int)a, (int)b));
    return (void *)(fs_charge_list_take_from_tail((void *)(int)p, (int)a, (int)b));
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_entry_count_loaded(void **work, Entry_275ce0 *record)
{
    int i;
    void *table;
    int kind;
    unsigned char *start;
    int count;
    int id;
    unsigned char *end;
    int length;
    int first, limit, other, offset;
    id = record->id;
    start = record->data;
    end = start + record->size;
    table = work[10];
    count = 0;
    fs_charge_function_entry_hook();
    length = cache_unit_get_range(table, &first, &limit, start, end);
    if (length > 0) {
        for (i = first; i < limit; ++i) {
            kind = cache_unit_get_state(table, i, &other, &offset);
            if (kind && other == id && i == cache_unit_get_index(table, (void *)(start + offset)))
                ++count;
        }
    }
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_add_counts(int *p,int delta,int balance)
{
    fs_charge_function_entry_hook();
    if (p) {
        p[9] += delta;
        p[11] += balance;
        if (p[11] < 0) fs_charge_hook_empty();
    }
    return p != 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_entry_compare(const void *a, const void *b)
{
    int result;
    const Entry_275ce0 *left = a;
    const Entry_275ce0 *right = b;
    int x, y;
    fs_charge_function_entry_hook();
    switch (left->kind) {
    case 0:
    default:
        x = 2; break;
    case 1:
        x = 1; break;
    case 2:
        x = 0;
    }
    switch (right->kind) {
    case 0:
    default:
        y = 2; break;
    case 1:
        y = 1; break;
    case 2:
        y = 0;
    }
    result = x - y;
    if (result) return result;
    switch (x) {
    case 2:
        result = 0;
        break;
    case 1:
        result = -(left->lock - right->lock);
        break;
    case 0:
        result = left->priority - right->priority;
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_scale_unit_count(int a,int b)
{
    long long first = a;
    long long second = b;
    int result;
    fs_charge_function_entry_hook();
    result = __divdi3(multiply_int64(first,second) + 65535, 65536);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
void *fs_charge_entry_take_unit_block(void **work, Entry_275ce0 *record, int slot)
{
    void *item = 0;
    int first;
    unsigned char *start;
    void *table, *list;
    int size;
    unsigned char *address;
    int id, offset, other, second;
    start = record->data;
    table = work[10];
    fs_charge_function_entry_hook();
    first = cache_unit_get_index(table, (void *)start);
    if (first <= slot && slot < first + record->count) {
        list = record->list;
        size = record->size;
        address = (unsigned char *)cache_unit_get_address(table, slot);
        id = record->id;
        offset = address - start;
        item = fs_charge_list_take_either_end((void *)list, (void *)(&id), (void *)(&offset), offset < size / 2);
        if (item) fs_charge_block_get_info(item, &other, &second, 0);
    }
    return item;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_entry_release_units(Entry_2761d0 *root, void *output, Entry_2761d0 *source, int *unmatched)
{
    void *table = root->table;
    int added = 0, skipped = 0;
    int type, value;
    Entry_2761d0 *entries = root->entries;
    int count = root->count;
    int left, index, kind;
    Entry_2761d0 *entry;
    int remaining;
    void *item, *queue;
    fs_charge_function_entry_hook();
    left = source->count;
    type = source->type;
    index = cache_unit_get_index(table, (void *)source->index);
    while (left > 0) {
        kind = cache_unit_get_state(table, index, &value, 0);
        if (kind == 3 && type == value) {
            remaining = count;
            entry = entries;
            while (remaining > 0) {
                if (entry != source) {
                    item = fs_charge_entry_take_unit_block((void **)root, (Entry_275ce0 *)entry, index);
                    if (item) {
                        fs_charge_swap_unit((int *)root, index, (int)item);
                        fs_charge_add_counts((int *)entry, 1, 0);
                        fs_charge_list_insert_sorted(output, (int)item);
                        added++;
                    } else {
                        item = (void *)fs_charge_list_take(root->spare, 0, 0);
                        if (item) {
                            fs_charge_save_unit((int *)root, index, (int)item);
                            fs_charge_list_insert_sorted(output, (int)item);
                            added++;
                        } else {
                            fs_charge_discard_unit((int *)root, index);
                            skipped++;
                        }
                    }
                    fs_charge_add_counts((int *)source, -1, 0);
                }
                --remaining;
                ++entry;
            }
        }
        --left;
        ++index;
    }
    queue = source->queue;
    while ((item = (void *)fs_charge_list_take(queue, 0, 0)) != 0) fs_charge_list_insert_from_tail(output, (int)item);
    if (unmatched) *unmatched = skipped;
    return added;
}
#pragma optimization_level reset

#pragma optimization_level 0
Entry *fs_charge_find_entry(int *p,int id)
{
    Entry *entry;
    int left;
    Entry *result=0;
    int allow_empty;
    left=p[7];
    allow_empty=p[13];
    fs_charge_function_entry_hook();
    for(entry=*(Entry **)(p+12);left>0;left--,entry++){
        if(!entry->words[0]) {
            if(!allow_empty) continue;
        break;
        } else if(entry->words[1]==id){
            result=entry;
            break;
        }
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_return_blocks(void **work, void *pending, int *out)
{
    Entry_275ce0 *record;
    void *node, *list;
    int size;
    int added = 0, missing = 0;
    int id, offset;
    fs_charge_function_entry_hook();
    while ((node = (void *)fs_charge_list_take_from_tail(pending, 0, 0)) != 0) {
        fs_charge_block_get_info(node, &id, &offset, 0);
        record = (Entry_275ce0 *)fs_charge_find_entry((int *)work, id);
        if (record) {
            list = record->list;
            size = record->size;
            fs_charge_list_insert_either_end((void *)((int)list), (void *)((int)node), offset < size / 2);
            fs_charge_add_counts((int *)record, 0, 1);
            ++added;
        } else {
            fs_charge_list_insert_sorted(work[11], (int)node);
            ++missing;
        }
    }
    if (out) *out = missing;
    return added;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_sort_entries(int *p)
{
    int src=p[7];
    int dst=p[12];
    fs_charge_function_entry_hook();
    qsort((void *)dst, src, 56, fs_charge_entry_compare);
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_find_request(void **work, int key, int *p1, int *p2, int *p3, int *p4, int *p5)
{
    int i, status;
    int result = -1;
    void *table = work[17];
    int count;
    int id, a, b, c, d, e;
    fs_charge_function_entry_hook();
    count = fs_charge_table_get_count(table);
    for (i = 0; i < count; i++) {
        status = fs_charge_table_read_at(table, i, &id, &a, &b, &c, &d, &e);
        if (status >= 0 && key == id) {
            result = i;
            if (p1) *p1 = a;
            if (p2) *p2 = b;
            if (p3) *p3 = c;
            if (p4) *p4 = d;
            if (p5) *p5 = e;
            break;
        }
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_update_entries(Root *root)
{
    Queue queue;
    int result = 0;
    int dirty = root->dirty;
    void *table = root->table;
    int added = 0;
    int base, span, mode, scale, flags;
    int id, status, limit, left, start, kind, count, remaining;
    Options *entry;
    int end, index;
    fs_charge_function_entry_hook();
    fs_charge_list_init(&queue);
    left = root->count;
    entry = root->entries;
    for (; left > 0; left--, entry++) {
        if (!entry->kind) {
            if (!dirty) continue;
            break;
        }
        {
            id = entry->first;
            status = fs_charge_find_request((void **)root, id, &base, &span, &mode, &scale, &flags);
            if (status >= 0) {
                kind = 2;
                count = entry->count;
                if (entry->second != base || entry->span != span) {
                    if (entry->busy > 0) {
                        if (entry->kind == 2) flags = 0;
                        kind = 1;
                        root->dirty = 0;
                        fs_charge_wake_worker(root);
                    } else {
                        start = base;
                        end = start + span;
                        count = cache_unit_get_range(table, 0, &index, (void *)start, (void *)end);
                        if (entry->second != base) {
                            added += fs_charge_entry_release_units((Entry_2761d0 *)root, (void *)&queue, (Entry_2761d0 *)entry, 0);
                            entry->second = base;
                            entry->used = 0;
                            entry->busy = 0;
                        } else if (count < entry->count) {
                            remaining = entry->count - count;
                            while (remaining > 0) {
                                fs_charge_discard_unit((int *)root, index);
                                fs_charge_add_counts((int *)entry, -1, 0);
                                remaining--;
                                index++;
                            }
                        }
                        entry->span = span;
                        entry->count = count;
                    }
                }
                entry->mode = mode;
                entry->scale = scale;
                limit = fs_charge_scale_unit_count(count, scale);
                entry->limit = limit;
            } else {
                if (entry->kind == 2) flags = 0;
                kind = 1;
            }
            entry->kind = kind;
            entry->flags = flags;
        }
    }
    fs_charge_return_blocks((void **)root, &queue, 0);
    fs_charge_list_check_empty((int *)&queue);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_add_new_entries(Root *root)
{
    union { Options sample; __int128 align; } source;
    int size;
    void *catalog = root->catalog;
    int count = root->count;
    Options *last = root->entries + count - 1;
    int added = 0, end, limit, left, first, slots;
    void *queue;
    Options *entry;
    void *item;
    int i, id, base, span, mode, scale, flags;
    fs_charge_function_entry_hook();
    size = fs_charge_table_get_count(catalog);
    source.sample.kind = 2;
    for (i = 0; i < size; ++i) {
        fs_charge_table_read_at(catalog, i, &id, &base, &span, &mode, &scale, &flags);
        entry = (Options *)fs_charge_find_entry((int *)root, id);
        if (!entry) {
            source.sample.mode = mode;
            left = count;
            entry = last;
            while (left > 0) {
                if (fs_charge_entry_compare((const void *)&source.sample, (const void *)entry) < 0) {
                    if (entry->kind) {
                        queue = entry->queue;
                        while ((item = (void *)fs_charge_list_take_from_tail(queue, 0, 0)) != 0)
                            fs_charge_list_insert_sorted(root->spare, (int)item);
                    }
                    entry->first = id;
                    entry->kind = 2;
                    entry->second = base;
                    entry->span = span;
                    entry->mode = mode;
                    entry->scale = scale;
                    entry->flags = flags;
                    first = base;
                    end = first + span;
                    slots = cache_unit_get_range(root->table, 0, 0, (void *)first, (void *)end);
                    limit = fs_charge_scale_unit_count(slots, scale);
                    entry->count = slots;
                    entry->limit = limit;
                    entry->used = 0;
                    entry->busy = 0;
                    added++;
                    root->dirty = 0;
                    break;
                }
                left--;
                entry--;
            }
            if (left <= 0) continue;
        }
    }
    return added;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_refresh_entries(void *p)
{
    fs_charge_function_entry_hook();
    fs_charge_update_entries(p);
    fs_charge_sort_entries(p);
    fs_charge_add_new_entries(p);
    fs_charge_sort_entries(p);
    return 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_restore_blocks(Root *root)
{
    extern void fs_charge_debug_printf(char *);
    Queue deferred;
    int result = 0, left, type, offset, size, id, relative;
    int base, kind;
    void *table = root->table;
    int priority;
    void *queue;
    int index;
    Options *other, *entry;
    void *item;
    fs_charge_function_entry_hook();
    fs_charge_list_init(&deferred);
    left = root->count;
    entry = root->entries;
    while (left > 0) {
        queue = entry->queue;
        while ((item = (void *)fs_charge_list_take(queue, 0, 0)) != 0) {
            base = entry->second;
            fs_charge_add_counts((int *)entry, 0, -1);
            fs_charge_block_get_info(item, &type, &offset, &size);
            index = cache_unit_get_index(table, (void *)(base + offset));
            kind = cache_unit_get_state(table, index, &id, &relative);
            switch (kind) {
            case 1:
                fs_charge_restore_unit((int *)root, index, (int)item);
                fs_charge_list_insert_sorted(root->spare, (int)item);
                fs_charge_add_counts((int *)entry, 1, 0);
                break;
            case 3:
                other = (Options *)fs_charge_find_entry((int *)root, id);
                if (!other) {
                    fs_charge_restore_unit((int *)root, index, (int)item);
                    fs_charge_list_insert_sorted(root->spare, (int)item);
                    fs_charge_add_counts((int *)entry, 1, 0);
                } else if (other == entry) {
                    if (relative != offset) {
                        fs_charge_swap_unit((int *)root, index, (int)item);
                        fs_charge_list_insert_either_end((void *)((int)queue), (void *)((int)item), 0);
                        fs_charge_add_counts((int *)entry, 1, 0);
                        fs_charge_add_counts((int *)entry, -1, 0);
                        fs_charge_add_counts((int *)entry, 0, 1);
                        fs_charge_debug_printf(fs_charge_unit_overlap_warning_text);
                    } else {
                        fs_charge_list_insert_sorted(root->spare, (int)item);
                        fs_charge_debug_printf(fs_charge_unit_duplicate_warning_text);
                    }
                } else {
                    priority = fs_charge_entry_compare((const void *)entry, (const void *)other);
                    if (priority >= 0) fs_charge_list_insert_from_tail(&deferred, (int)item);
                    else if (priority < 0) {
                        fs_charge_swap_unit((int *)root, index, (int)item);
                        fs_charge_list_insert_sorted(other->queue, (int)item);
                        fs_charge_add_counts((int *)entry, 1, 0);
                        fs_charge_add_counts((int *)other, -1, 1);
                    }
                }
                break;
            default:
                fs_charge_list_insert_from_tail(&deferred, (int)item);
                break;
            }
        }
        while ((item = (void *)fs_charge_list_take(&deferred, 0, 0)) != 0) {
            fs_charge_list_insert_from_tail(queue, (int)item);
            fs_charge_add_counts((int *)entry, 0, 1);
        }
        --left;
        ++entry;
    }
    fs_charge_list_check_empty((int *)&deferred);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
Entry_277230 *fs_charge_find_block_donor(Table *p)
{
    /* Address arithmetic mirrors the R5900 cursor after the final entry. */
    Entry_277230 *item;
    int left;
    Entry_277230 *answer = 0;
    int count;
    fs_charge_function_entry_hook();
    if (fs_charge_list_get_count((void *)p->status) <= 0) {
        item = 0;
        count = p->count;
        left = count;
        item = (Entry_277230 *)((unsigned)&p->entries[count] - sizeof(Entry_277230));
        while (left > 0) {
            if (fs_charge_list_get_count((void *)item->status) > 0) {
                answer = item;
                break;
            }
            --left;
            item = (Entry_277230 *)((unsigned)item - sizeof(Entry_277230));
        }
    }
    return answer;
}
#pragma optimization_level reset

#pragma optimization_level 0
#pragma divbyzerocheck on
int fs_charge_pick_next_unit(Root *root, Options *entry, Options *spare, int *action, Options **target)
{
    Queue deferred;
    int dirty, i, index, kind, count;
    void *item;
    int slot;
    Options *other;
    int mode;
    int result, limit, existing, queued;
    void *table;
    int id, start;
    void *queue;
    int base, first, state, offset, relative, owner, position, order, preference, priority;
    other = 0;
    mode = 0;
    result = -1;
    limit = entry->limit;
    existing = fs_charge_entry_count_loaded((void **)root, (Entry_275ce0 *)entry);
    queued = fs_charge_list_get_count((void *)entry->queue);
    dirty = root->dirty;
    fs_charge_function_entry_hook();
    if (existing + queued < limit) {
        table = root->table;
        count = entry->count;
        id = entry->first;
        start = entry->extra;
        queue = entry->queue;
        base = entry->second;
        first = cache_unit_get_index(table, (void *)base);
        state = 0;
        fs_charge_list_init(&deferred);
        for (i = 0; i < count; i++) {
            slot = (i + start) % count;
            index = first + slot;
            offset = cache_unit_get_address(table, index);
            relative = offset - base;
            kind = cache_unit_get_state(table, index, &owner, &position);
            if (existing > 0 && kind != 1 && id == owner) {
                --existing;
                continue;
            }
            if (queued > 0) {
                item = fs_charge_list_take_either_end((void *)queue, (void *)(&id), (void *)(&relative), slot < count / 2);
                if (item) {
                    --queued;
                    fs_charge_list_insert_either_end((void *)(&deferred), (void *)item, slot < count / 2);
                    continue;
                }
            }
            if (kind == 1) mode = 0;
            else {
                other = (Options *)fs_charge_find_entry((int *)root, owner);
                if (other) {
                    if (kind != 4) {
                        if (dirty) order = other - entry;
                        else order = fs_charge_entry_compare((const void *)other, (const void *)entry);
                        if (order >= 0) goto compare;
                    }
                    if (spare) {
                        if (dirty) preference = entry - spare;
                        else preference = fs_charge_entry_compare((const void *)entry, (const void *)spare);
                        if (preference >= 0) continue;
                    }
                    mode = 3;
                    goto selected;
compare:
                    if (spare) {
                        if (dirty) priority = other - spare;
                        else priority = fs_charge_entry_compare((const void *)other, (const void *)spare);
                        if (priority >= 0) goto skip;
                    }
                    mode = 2;
                    goto selected;
skip:
                    mode = 1;
                } else mode = 1;
            }
selected:
            entry->extra = slot + 1;
            result = index;
            break;
        }
        while ((item = fs_charge_list_take_either_end((void *)(&deferred), (void *)0, (void *)0, 0)) != 0)
            fs_charge_list_insert_either_end((void *)queue, (void *)item, 0);
        fs_charge_list_check_empty((int *)&deferred);
    }
    if (target) *target = other;
    if (action) *action = mode;
    return result;
}
#pragma optimization_level reset
#pragma divbyzerocheck reset

#pragma optimization_level 0
int fs_charge_start_next_read(Root *root)
{
    int kind;
    Options *other;
    int dirty, left, count;
    Options *spare;
    int index, result = 0;
    void *item;
    Options *entry;
    dirty = root->dirty;
    fs_charge_function_entry_hook();
    spare = (Options *)fs_charge_find_block_donor((Table *)root);
    left = root->count;
    entry = root->entries;
    for (; left > 0; left--, entry++) {
        if (entry->kind != 2) {
            if (!dirty) continue;
            break;
        }
        index = fs_charge_pick_next_unit(root, entry, spare, &kind, &other);
        if (index < 0) continue;
        count = 1;
        switch (kind) {
        case 0:
            result = fs_charge_read_unit(root, entry, index, count);
            fs_charge_add_counts((int *)entry, result, 0);
            break;
        case 1:
            fs_charge_discard_unit((int *)root, index);
            result = fs_charge_read_unit(root, entry, index, count);
            fs_charge_add_counts((int *)entry, result, 0);
            break;
        case 2:
            if (spare) {
                item = (void *)fs_charge_list_take(spare->queue, 0, 0);
                fs_charge_add_counts((int *)spare, 0, -1);
            } else item = (void *)fs_charge_list_take(root->spare, 0, 0);
            if (item) {
                fs_charge_save_unit((int *)root, index, (int)item);
                fs_charge_list_insert_either_end((void *)((int)other->queue), (void *)((int)item), 0);
                fs_charge_add_counts((int *)other, -1, 1);
                result = fs_charge_read_unit(root, entry, index, count);
                fs_charge_add_counts((int *)entry, result, 0);
            }
            break;
        case 3:
            if (spare) {
                item = (void *)fs_charge_list_take(spare->queue, 0, 0);
                fs_charge_add_counts((int *)spare, 0, -1);
            } else item = (void *)fs_charge_list_take(root->spare, 0, 0);
            if (item) {
                result = fs_charge_read_block((Object *)root, entry, index, (int)item);
                fs_charge_list_insert_either_end((void *)((int)entry->queue), (void *)((int)item), 0);
                fs_charge_add_counts((int *)entry, 0, result);
            }
            break;
        }
        break;
    }
    if (result == 0) {
        /* The original tests for an empty result but discards the condition. */
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_process_loads(volatile int a)
{
    int result=0;
    fs_charge_function_entry_hook();
    fs_charge_restore_blocks((Root *)a);
    (void)((result=fs_charge_start_next_read((Root *)a))>0);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_publish_status(Work_277bd0 *work)
{
    Slot *slot;
    Entry_277bd0 *record;
    int kind, used, queued, valid;
    void *active;
    int remaining;
    void *data;
    int index, ready, required, count, lock, bytes, inUse, backlog;
    remaining = work->count;
    record = work->records;
    slot = work->output->slots;
    index = 0;
    fs_charge_function_entry_hook();
    for (; remaining > 0; --remaining, ++record, ++slot) {
        kind = record->kind;
        if (kind) {
            slot->id = record->id;
            slot->data = data = record->data;
            slot->size = record->size;
            slot->key = record->key;
            slot->state = record->state;
            slot->ready = ready = record->ready;
            required = record->count;
            count = record->count;
            used = fs_charge_entry_count_loaded((void **)work, (Entry_275ce0 *)record);
            lock = record->lock;
            queued = fs_charge_list_get_count((void *)record->list);
            bytes = count * work->unit;
            inUse = work->unit * (used + queued);
            backlog = queued * work->unit;
            if (kind == 2 && ready && used == required) {
                valid = 1;
                active = data;
            } else {
                valid = 0;
                active = 0;
            }
            slot->index = index++;
            slot->active = active;
            slot->bytes = bytes;
            slot->inUse = inUse;
            slot->queued = backlog;
            slot->valid = valid;
        }
    }
    work->output->count = index;
    return index;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_is_idle(int *p)
{
    int result;
    fs_charge_lock((S *)p);
    result=p[5];
    fs_charge_unlock((S *)p);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
void fs_charge_thread_main(int *arg)
{
    int *work = arg;
    int idle = 1;
    int status;
    fs_charge_function_entry_hook();
    for (;;) {
        if (idle) {
            fs_charge_lock((S *)work);
            work[5] = 1;
            fs_charge_unlock((S *)work);
        }
        if (fs_charge_wait_wake(work, idle == 1)) {
            fs_charge_lock((S *)work);
            work[5] = 0;
            status = fs_charge_table_copy((Table_277e00 *)work[17], (Table_277e00 *)work[15]);
            fs_charge_update_locks(work, 0);
            fs_charge_refresh_entries((void *)work);
            fs_charge_publish_status((Work_277bd0 *)work);
            fs_charge_unlock((S *)work);
        } else {
            fs_charge_lock((S *)work);
            work[5] = 0;
            fs_charge_publish_status((Work_277bd0 *)work);
            fs_charge_unlock((S *)work);
        }
        idle = !fs_charge_process_loads((volatile int)work);
        fs_charge_update_locks(work, 1);
    }
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_create_thread(State *state, void *buffer, int size, int priority)
{
    State *work = state;
    int thread, first, second;
    fs_charge_function_entry_hook();
    first = thread_import_create_sema(1, 1, 0);
    second = thread_import_create_sema(1, 0, 0);
    thread = thread_import_create_thread(fs_charge_thread_main, buffer, size, priority);
    if (thread < 0 || second < 0 || first < 0) {
        if (first >= 0) thread_import_delete_sema(first);
        if (second >= 0) thread_import_delete_sema(second);
        if (thread >= 0) thread_import_delete_thread(thread);
        thread = -1;
    } else {
        work->buffer = buffer;
        work->size = size;
        work->thread = thread;
        work->first = first;
        work->second = second;
    }
    return thread;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_start_thread(State *p) { fs_charge_function_entry_hook(); return thread_import_start_thread(p->thread,p); }
#pragma optimization_level reset

#pragma optimization_level 0
#pragma divbyzerocheck on
int fs_charge_is_request_valid(Work_2780a0 *work, int key, unsigned char *ptr, int bytes)
{
    int ok;
    unsigned char *begin;
    int *pool;
    unsigned char *base;
    unsigned char *storage;
    int stride;
    pool = work->pool;
    begin = ptr;
    fs_charge_function_entry_hook();
    cache_unit_table_get_info(pool, 0, &stride, &storage);
    base = storage;
    if (!bytes) ok = 0;
    else if ((begin - base) % stride) ok = 0;
    else if (fs_charge_table_find_number(work->queue, key, 0, 0, 0, 0, 0) >= 0) ok = 0;
    else ok = 0 < cache_unit_get_range(pool, 0, 0, begin, begin + bytes);
    return ok;
}
#pragma optimization_level reset
#pragma divbyzerocheck reset

#pragma optimization_level 0
#pragma divbyzerocheck on
int fs_charge_get_work_size(int stride, int bytes, int reserved, int count)
{
    int total = 0;
    fs_charge_function_entry_hook();
    total += 0x50;
    total += cache_unit_table_get_size(bytes / stride);
    total += 12;
    total += count * 56;
    total += count * 12;
    total += (reserved / stride) * 28;
    total += fs_charge_table_get_size(count) * 4;
    total += -total & 15;
    total += 4096;
    return total;
}
#pragma optimization_level reset
#pragma divbyzerocheck reset

#pragma optimization_level 0
#pragma divbyzerocheck on
State *fsChargeInitCtrl(int unit, int count, Read read, int context, void *storage, int capacity, char *buffer, int bytes, char *arena, int size, int priority)
{
    char *end;
    int required;
    Queue *spare;
    int left;
    char *data;
    int i;
    Queue *queue;
    Block *item;
    char *cursor;
    State *root;

    fs_charge_function_entry_hook();
    required = fs_charge_get_work_size(unit, capacity, bytes, count);
    cursor = arena;
    end = cursor + size;
    root = (State *)cursor;
    cursor = (char *)(root + 1);
    root->unit = unit;
    root->count = count;
    root->read = read;
    root->context = context;
    root->required = required;
    root->size_48 = size;
    root->table = cache_unit_table_init(capacity / unit, unit, cursor, storage);
    cursor += cache_unit_table_get_size(capacity / unit);
    spare = (Queue *)cursor;
    root->spare = spare;
    cursor = (char *)(spare + 1);
    fs_charge_list_init(spare);
    root->entries = (Options *)cursor;
    cursor = (char *)(root->entries + count);
    root->dirty = 0;
    for (i = 0; i < count; ++i) {
        queue = (Queue *)cursor;
        root->entries[i].queue = queue;
        cursor = (char *)(queue + 1);
        fs_charge_list_init(queue);
    }
    left = bytes / unit;
    data = buffer;
    while (left > 0) {
        item = (Block *)cursor;
        cursor = (char *)(item + 1);
        fs_charge_block_init(item, data, unit);
        fs_charge_list_insert_sorted(root->spare, (int)item);
        --left;
        data += unit;
    }
    root->first_38 = fs_charge_table_init(cursor, count);
    cursor += fs_charge_table_get_size(count);
    root->second_3c = fs_charge_table_init(cursor, count);
    cursor += fs_charge_table_get_size(count);
    root->third = fs_charge_table_init(cursor, count);
    cursor += fs_charge_table_get_size(count);
    root->fourth = fs_charge_table_init(cursor, count);
    cursor += fs_charge_table_get_size(count);
    cursor += -(int)cursor & 15;
    fs_charge_create_thread(root, cursor, end - cursor, priority);
    debug_printf(fs_charge_init_heading_text);
    debug_printf(fs_charge_ctrl_format_text, root);
    debug_printf(fs_charge_mctrl_format_text, root->table);
    debug_printf(fs_charge_cctrl_format_text, root->spare);
    debug_printf(fs_charge_dctrl_format_text, root->entries);
    debug_printf(fs_charge_req0_format_text, root->first_38);
    debug_printf(fs_charge_req1_format_text, root->second_3c);
    debug_printf(fs_charge_req2_format_text, root->third);
    debug_printf(fs_charge_req3_format_text, root->fourth);
    fs_charge_start_thread(root);
    return root;
}
#pragma optimization_level reset
#pragma divbyzerocheck reset

#pragma optimization_level 0
int fs_charge_clear_requests(S_278670 *p) { fs_charge_function_entry_hook(); return fs_charge_table_clear((void *)p->value); }
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_add_request(int *p,int a,int b,int c,int d,int e,int f)
{
    int result;
    fs_charge_function_entry_hook();
    if(fs_charge_is_request_valid((Work_2780a0 *)p,a,(unsigned char *)b,c)) result=fs_charge_table_add((void *)p[14], a, b, c, d, e, f);
    else result=-1;
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_commit_requests(int *p)
{
    int result;
    fs_charge_function_entry_hook();
    fs_charge_lock((S *)p);
    result = fs_charge_table_copy((void *)p[15],(void *)p[14]);
    fs_charge_table_sort((void *)p[15]);
    fs_charge_unlock((S *)p);
    fs_charge_wake_worker((Root *)p);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_update_request_status(int *p,int repeat)
{
    int result;
    fs_charge_function_entry_hook();
    repeat=0;
    do {
        fs_charge_lock((S *)p);
        result=fs_charge_table_match_results((void *)p[16], (void *)p[14], 3);
        fs_charge_unlock((S *)p);
    } while(repeat);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_get_request(int *p, int arg1, char *arg2, int arg3, int arg4, int arg5, int arg6, int arg7)
{
    fs_charge_function_entry_hook();
    return fs_charge_table_get_params(p[14], arg1, (void *)arg2, (void *)arg3, (void *)arg4, (void *)arg5, (void *)arg6, (void *)arg7);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_get_request_status(int *p, int arg1, int arg2, int arg3, int arg4, int arg5, char *arg6)
{
    fs_charge_function_entry_hook();
    return fs_charge_table_get_results((void *)p[14], arg1, (void *)arg2, (void *)arg3, (void *)arg4, (void *)arg5, (void *)arg6);
}
#pragma optimization_level reset
