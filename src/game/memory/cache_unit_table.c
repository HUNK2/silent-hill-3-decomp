/* memory/cache_unit_table: 0x00279840 to 0x0027aba0. The grouping is likely. */

#include "game/memory/cache_unit_table.h"
#include "game/file/fsserve.h"

typedef struct Entry Entry;

/* Caller contract: count and stride are positive, and both storage
   addresses are valid. 00195a40 -> 0027d0e0 -> 002782c0 uses 136 entries
   of 65536 bytes. The debug command in 00279690 must supply valid inputs.
   The original code leaves the returned register unset on invalid input. */
typedef struct { int kind, id, offset; } Record;
typedef struct { Record *records; int count, stride; void *base; } Table;
/* A successful header read supplies a nonzero stride. Layout and field names are provisional. */
struct Entry {
    int words[3];
};
typedef struct {
    Entry *entries;
    int count;
} Table_279a40;
typedef struct { Entry *items; int count, stride; char *base; } Pool;
typedef struct { Record *items; } Table_279fa0;
typedef int (*Transfer)(void *, void *, int, int *, int *, int *, void *);
/* The function pointer in t3 and argument cursor from the stack are both forwarded to 00279fa0. */
typedef int (*Callback)(unsigned char *, unsigned char *, int, int *, int *, int *, unsigned char *);
/* Callback positions follow the indirect call in 00279fa0. Argument meanings remain provisional. */
/* EE varargs use 8-byte slots from the register save area before the stack arguments. */
typedef int (*Callback_27a4c0)(int, int, int, int *, int *, int *, unsigned char *);
/* The file transfer callback handles a zero prefix for negative offsets.
   Arguments follow the four eight-byte slots from 0027aba0. */
typedef union { unsigned long long slot; int value; } Argument;
/* 001522d0 stores a 64-bit file size at offset 32. This caller
   uses its low word. Remaining stat fields are opaque. */
typedef struct { int fields[8]; int length, high; int misc[14]; } FileInfo;
typedef int (*Transfer_27aba0)(signed char *, signed char *, int, int *, int *, int *, const Argument *);

extern int debug_printf(const char *, ...);
extern int cache_unit_table_get_info(const int *p, int *a, int *b, int *c);
extern Entry *cache_unit_get_record(Table_279a40 *table, int index);
extern Entry *cache_unit_find_record(Pool *pool, char *addr);
extern int cache_unit_find_index(Entry **p, char *id);
extern unsigned cache_unit_count_run(void *table, int index, unsigned maxCount, int *outState, int *outKey, unsigned *outOffset);
extern int cache_unit_transfer_run(Table_279fa0 *table, char *dest, int start, int length, int *outKind, int *outID, int *outOffset, Transfer transfer, void *arg);
extern int cache_unit_transfer_units_va(void *table, unsigned char *base, int start, int count, int *total, int *skipped, int *runs, Callback callback, unsigned char *args);
extern int cache_unit_transfer_memory_va(void *table, unsigned char *ptr, int size, int *total, int *skipped, int *runs, Callback callback, unsigned char *args);
extern int cache_unit_transfer_memory(int a, int b, int c, int *d, int *e, int *f, Callback_27a4c0 g, ...);
extern int cache_unit_read_file_callback(signed char *base, signed char *ptr, int length, int *kind, int *id, int *relative, const Argument *args);
extern const char cache_unit_transfer_range_format_text[];
extern char cache_unit_transfer_request_format_text[];
extern const char cache_unit_load_file_format_text[];

#pragma optimization_level 0
int cache_unit_table_get_size(int x) { return x*12+16; }
#pragma optimization_level reset

#pragma optimization_level 0
Table *cache_unit_table_init(int count, int stride, char *storage, void *base)
{
    Record *record;
    Table *table;
    if (storage && base && count > 0 && stride > 0) {
        table = (Table *)storage;
        storage = (char *)(table + 1);
        record = (Record *)storage;
        table->records = record;
        table->stride = stride;
        table->count = count;
        table->base = base;
        for (; count > 0; --count, ++record)
            record->kind = 1;
    }
    return table;
}
#pragma optimization_level reset

#pragma optimization_level 0
int cache_unit_table_get_info(const int *p, int *a, int *b, int *c)
{
    if (p) {
        if (a) *a = p[1];
        if (b) *b = p[2];
        if (c) *c = p[3];
    }
    return p != 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
int cache_unit_get_address(char *id, int index)
{
    int result=0;
    int count, stride, base;
    if (cache_unit_table_get_info((int *)id,&count,&stride,&base)) {
        if (index < count) {
            int start=base;
            result=start+index*stride;
        }
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
Entry *cache_unit_get_record(Table_279a40 *table, int index)
{
    Entry *entry = 0;
    if (table && 0 <= index && index < table->count)
        entry = &table->entries[index];
    return entry;
}
#pragma optimization_level reset

#pragma optimization_level 0
#pragma divbyzerocheck on
Entry *cache_unit_find_record(Pool *pool, char *addr)
{
    Entry *result = 0;
    int delta, index;
    char *base;
    int stride, count;

    if (cache_unit_table_get_info((int *)pool, &count, &stride, (int *)&base)) {
        char *origin = base;
        char *p = addr;
        delta = p - origin;
        if (delta >= 0) {
            index = delta / stride;
            if (index < count) result = &pool->items[index];
        }
    }
    return result;
}
#pragma optimization_level reset
#pragma divbyzerocheck reset

#pragma optimization_level 0
int cache_unit_find_index(Entry **p, char *id)
{
    Entry *entry=cache_unit_find_record((Pool *)p,(char *)id);
    int index;
    if(entry) index=entry-*p;
    else index=-1;
    return index;
}
#pragma optimization_level reset

#pragma optimization_level 0
int cache_unit_get_index(void *table,const unsigned char *address) {
     const unsigned char *p=address; return cache_unit_find_index(table, (char *)p); }
#pragma optimization_level reset

#pragma optimization_level 0
int cache_unit_get_range(void *pool, int *from, int *to, const unsigned char *begin, const unsigned char *end)
{
    extern int cache_unit_find_index(Entry **p, char *id);
    int last;
    int count;
    int first;
    const unsigned char *lo = begin;
    const unsigned char *hi = end;
    count = 0;
    if (lo < hi) {
        first = cache_unit_find_index(pool, (void *)lo);
        last = cache_unit_find_index(pool, (void *)(hi - 1));
        if (first >= 0 && last >= 0) {
            ++last;
            count = last - first;
            if (count < 0) count = 0;
        }
        if (from) *from = first;
        if (to) *to = last;
    }
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int cache_unit_get_state(char *a, int b, int *x, int *y)
{
    int *entry;
    int kind=0;
    entry=(int *)cache_unit_get_record((Table_279a40 *)a,b);
    if(entry){
        kind=entry[0];
        if(kind!=0 && kind!=1){
            if(x) *x=entry[1];
            if(y) *y=entry[2];
        }
    }
    return kind;
}
#pragma optimization_level reset

#pragma optimization_level 0
unsigned cache_unit_count_run(void *table, int index, unsigned maxCount,
                      int *outState, int *outKey, unsigned *outOffset)
{
    int state;
    unsigned count;
    int initial;
    int i;
    unsigned expected;
    int key;
    unsigned offset;
    int stride;
    int nextKey;
    unsigned nextOffset;

    initial = cache_unit_get_state((void *)((int)table), index, &key, (int *)&offset);
    if (initial == 0) count = 1;
    else if (initial == 2) count = 1;
    else {
        expected = offset;
        cache_unit_table_get_info(table, 0, &stride, 0);
        count = 1;
        for (i = index + 1; count < maxCount; ++i) {
            state = cache_unit_get_state((void *)((int)table), i, &nextKey, (int *)&nextOffset);
            if (!state || state != initial) break;
            if (state != 1) {
                if (nextKey != key) break;
                expected += stride;
                if (nextOffset != expected) break;
            }
            ++count;
        }
        if (outState) *outState = initial;
        if (initial && initial != 1) {
            if (outKey) *outKey = key;
            if (outOffset) *outOffset = offset;
        }
    }
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
#pragma divbyzerocheck on
int cache_unit_transfer_run(Table_279fa0 *table, char *dest, int start, int length, int *outKind, int *outID, int *outOffset, Transfer transfer, void *arg)
{
    extern int cache_unit_count_run(Table_279fa0 *, int, int, int *, int *, int *);
    int kind, id, offset, originalID, originalOffset;
    char *src;
    int size, unit;
    int originalKind;
    Record *first, *end;
    int position, count;
    Record *item;
    count = cache_unit_count_run(table, start, length, &kind, &id, &offset);
    if (count <= 0) { count = 0; goto done; }
    if (kind != 0 && kind != 1 && kind != 3) { count = 0; goto done; }
    originalKind = kind;
    originalID = id;
    originalOffset = offset;
    first = &table->items[start];
    end = first + count;
    cache_unit_table_get_info((int *)table, 0, &unit, 0);
    src = (char *)cache_unit_get_address((void *)((int)table), start);
    if (!dest) dest = src;
    for (item = first; item < end; item++) item->kind = 2;
    size = transfer(dest, src, count * unit, &kind, &id, &offset, arg);
    if (size < 0) kind = 0;
    if (kind != 1 && kind != 3) kind = 0;
    else count = (size + unit - 1) / unit;
    position = offset;
    for (item = first; item < first + count; item++) {
        item->kind = kind;
        if (kind == 3) {
            item->id = id;
            item->offset = position;
            position += unit;
        }
    }
    for (; item < end; item++) item->kind = originalKind;
    if (!count) {
        kind = originalKind;
        id = originalID;
        offset = originalOffset;
    }
    if (!kind) count = -count;
    if (outKind) *outKind = kind;
    if (kind != 1) {
        if (outID) *outID = id;
        if (outOffset) *outOffset = offset;
    }
done:
    return count;
}
#pragma optimization_level reset
#pragma divbyzerocheck reset

#pragma optimization_level 0
int cache_unit_transfer_units_va(void *table, unsigned char *base, int start, int count,
                 int *total, int *skipped, int *runs, Callback callback, unsigned char *args)
{
    int length, index, result;
    int sum = 0;
    int end, seen, ignored, groups;
    unsigned char *ptr;
    int kind;
    if ((ptr = (unsigned char *)cache_unit_get_address((void *)((int)table), start)) != 0) {
        end = start + count;
        seen = 0;
        ignored = 0;
        groups = 0;
        if (!base) base = ptr;
        seen = 0;
        for (index = start; index < end; index += length) {
            length = cache_unit_count_run(table, index, end - index, &kind, 0, 0);
            if (length <= 0) break;
            seen += length;
            ++groups;
            if (kind != 0 && kind != 1 && kind != 3) {
                ignored += length;
            } else {
                result = cache_unit_transfer_run(table, (char *)base, index, length, &kind, 0, 0, (int (*)(void *, void *, int, int *, int *, int *, void *))callback, args);
                if (result < 0) {
                    sum = result;
                    break;
                }
                sum += result;
            }
        }
        if (total) *total = seen;
        if (skipped) *skipped = ignored;
        if (runs) *runs = groups;
    }
    return sum;
}
#pragma optimization_level reset

#pragma optimization_level 0
int cache_unit_transfer_units(int a, int b, int c, int d, int *e, int *f, int *g, Callback_27a4c0 h, ...)
{
    int result;
    unsigned char *args;
    args = (unsigned char *)__builtin_next_arg(h) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    result = cache_unit_transfer_units_va((void *)a, (unsigned char *)b, c, d, e, f, g, (int (*)(unsigned char *, unsigned char *, int, int *, int *, int *, unsigned char *))h, args);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int cache_unit_transfer_memory_va(void *table, unsigned char *ptr, int size, int *total, int *skipped, int *runs, Callback callback, unsigned char *args)
{
    int count;
    unsigned char *start = ptr;
    unsigned char *end = start + size;
    int first;
    debug_printf(cache_unit_transfer_range_format_text, ptr, size, start, end);
    count = cache_unit_get_range(table, &first, 0, start, end);
    if (count > 0)
        count = cache_unit_transfer_units_va(table, ptr, first, count, total, skipped, runs, callback, args);
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int cache_unit_transfer_memory(int a, int b, int c, int *d, int *e, int *f, Callback_27a4c0 g, ...)
{
    int result;
    unsigned char *args = (unsigned char *)__builtin_next_arg(g) -
           (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    debug_printf(cache_unit_transfer_request_format_text, b, c);
    result = cache_unit_transfer_memory_va((void *)a, (unsigned char *)b, c, d, e, f, (int (*)(unsigned char *, unsigned char *, int, int *, int *, int *, unsigned char *))g, args);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int cache_unit_set_locked(Table_279fa0 *table, int start, int id, int size, int mode)
{
    int end, index, base, kind, other, offset, relative;
    int first = start;
    int updated, count;
    Record *entry;
    int remaining;
    end = first + size;
    count = cache_unit_get_range(table, &index, 0, (unsigned char *)first, (unsigned char *)end);
    if (count > 0) {
        remaining = cache_unit_count_run(table, index, count, &kind, &other, (unsigned int *)&offset);
        base = cache_unit_get_address((void *)((int)table), index);
        relative = base - first;
        if (remaining == count &&
            (mode >= 0 ? kind == (mode ? 3 : 4) : (kind == 3 || kind == 4)) &&
            other == id && offset == relative) {
            updated = mode >= 0 ? (mode ? 4 : 3) : (kind == 4 ? 3 : 4);
            entry = &table->items[index];
            while (remaining > 0) {
                entry->kind = updated;
                entry++;
                remaining--;
            }
        } else count = 0;
    }
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int memory_fill_bytes(signed char *dst, signed char value, int count)
{
    int left = count;
    while (left > 0) {
        --left;
        *dst++ = value;
    }
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int cache_unit_read_file_callback(signed char *base, signed char *ptr, int length, int *kind, int *id, int *relative, const Argument *args)
{
    int chunk, position;
    signed char *dst;
    int total, offset, end, handle;
    signed char *start;
    int remaining;
    int selector;
    int status;
    handle = (++args - 1)->value;
    remaining = (++args - 1)->value;
    selector = (++args - 1)->value;
    offset = (++args - 1)->value;
    total = 0;
    end = offset + remaining;
    start = base;
    dst = ptr;
    position = dst - start;
    position += offset;
    offset = position;
    if (position < 0) {
        if (-position > length) chunk = length;
        else chunk = -position;
        if (chunk > 0) memory_fill_bytes(dst, 0, chunk);
        length -= chunk;
        position += chunk;
        dst += chunk;
        total += chunk;
    }
    if (position < end && length > 0) {
        chunk = end - position;
        if (length < chunk) {
            chunk = length;
        }
        status = fsserve_lseek(handle, position, 0);
        status = fsserve_read(handle, dst, chunk);
        total += chunk;
    }
    *kind = 3;
    *id = selector;
    *relative = offset;
    return total;
}
#pragma optimization_level reset

#pragma optimization_level 0
int cache_unit_load_file(void *table, signed char *dst, int count, int *used, int *skipped, int *runs,
                 const char *name, int id, int offset)
{
    extern int cache_unit_transfer_memory(void *, signed char *, int, int *, int *, int *, Transfer_27aba0, ...);
    int length, handle, result;
    FileInfo info;
    if (fsserve_file_exists(name)) {
        handle = fsserve_open(name, 0, 0);
        fsserve_fstat(handle, &info);
        length = info.length;
        if (count < 0) count = count + (length - offset) + 1;
        else if (length < offset + count) count = length - offset;
        debug_printf(cache_unit_load_file_format_text, name, dst, count, length - offset, id, offset);
        result = cache_unit_transfer_memory(table, dst, count, used, skipped, runs, cache_unit_read_file_callback, handle, length - offset, id, offset);
        fsserve_close(handle);
    } else result = 0;
    return result;
}
#pragma optimization_level reset
