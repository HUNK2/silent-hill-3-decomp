/* file/fs_charge_request_table: 0x00278930 to 0x002795a0. The grouping is likely. */

#include "game/file/fs_charge_request_table.h"

typedef struct Entry2 Entry2;

typedef struct { char data[48]; } Entry;
typedef struct { int capacity, count; Entry *entries; } Table;
struct Entry2 {
    int key;
    int b;
    int c;
    int d;
    int e;
    int f;
    int index;
    int a;
    int b_20;
    int c_24;
    int d_28;
    int e_2c;
};
typedef struct { int capacity, count; Entry2 *entries; } Table_2789b0;
/* The caller supplies a table header immediately before the backing array. */
typedef struct { int limit, count; void *entries; } Table_278c70;
typedef struct { int a, b, c, d, e, f, index; int extra[5]; } Entry_278cd0;
typedef struct { int capacity, count; Entry_278cd0 *entries; } Table_278cd0;
typedef struct { int unknown[3]; int key; } Entry_278e00;
/* --O0 matches the spilled arguments and unscheduled calls. Provisional matching criteria. */
typedef struct {
    int key, fields[5], flags;
    void *results[5];
} Record;
typedef struct { int a,b; } S;

extern void qsort(void *,int,int,int (*)(const Entry_278e00 *,const Entry_278e00 *));
extern Entry *fs_charge_table_get_at(Table *table, int index);
extern Entry2 *fs_charge_table_find_index(Table_2789b0 *table, int index);
extern Entry2 *fs_charge_table_find(Table_2789b0 *table, int key, const int *b, const int *c, const int *d, const int *e, const int *f);
extern int fs_charge_table_compare_key(const Entry_278e00 *left, const Entry_278e00 *right);

#pragma optimization_level 0
Entry *fs_charge_table_get_at(Table *table, int index)
{
    Entry *e = 0;
    int count;
    if (table && 0 <= index && index < (count = table->count))
        e = &table->entries[index];
    return e;
}
#pragma optimization_level reset

#pragma optimization_level 0
Entry2 *fs_charge_table_find_index(Table_2789b0 *table, int index)
{
    int i;
    Entry2 *entries;
    Entry2 *answer = 0;
    int count;

    if (table && 0 <= index && index < (count = table->count)) {
        entries = table->entries;
        if (index == entries[index].index) answer = &entries[index];
        else {
            for (i = 0; i < count; ++i) {
                if (index == entries[i].index) {
                    answer = &entries[i];
                    break;
                }
            }
        }
    }
    return answer;
}
#pragma optimization_level reset

#pragma optimization_level 0
Entry2 *fs_charge_table_find(Table_2789b0 *table, int key, const int *b, const int *c,
                    const int *d, const int *e, const int *f)
{
    Entry2 *item;
    int i;
    Entry2 *match = 0;
    int count;
    Entry2 *entries;

    if (table) {
        count = table->count;
        entries = table->entries;
        for (i = 0; i < count; ++i) {
            item = &entries[i];
            if (key == item->key &&
                (!b || *b == item->b) && (!c || *c == item->c) &&
                (!d || *d == item->d) && (!e || *e == item->e) &&
                (!f || *f == item->f))
                match = item;
        }
    }
    return match;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_get_size(int x) { return x*48+12; }
#pragma optimization_level reset

#pragma optimization_level 0
Table_278c70 *fs_charge_table_init(Table_278c70 *p, int limit)
{
    Table_278c70 *table = p;
    void *entries;
    if (table) {
        p = table + 1;
        entries = p;
        table->count = 0;
        table->limit = limit;
        table->entries = entries;
    }
    return table;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_add(Table_278cd0 *table, int a, int b, int c, int d, int e, int f)
{
    Entry_278cd0 *p;
    int index;
    if (table && (index = table->count) < table->capacity) {
        p = &table->entries[index];
        p->a = a;
        p->b = b;
        p->c = c;
        p->d = d;
        p->e = e;
        p->f = f;
        p->index = index;
        p->extra[0] = 0;
        p->extra[1] = 0;
        p->extra[2] = 0;
        p->extra[3] = 0;
        p->extra[4] = 0;
        table->count = index + 1;
    } else index = -1;
    return index;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_clear(int *p)
{
    int count;
    if (p && (count = p[1]) > 0) {
        p[1] = 0;
    } else {
        count = -1;
    }
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_compare_key(const Entry_278e00 *left, const Entry_278e00 *right)
{
    const Entry_278e00 *a = left;
    const Entry_278e00 *b = right;
    if (!a || !b) return (a != 0) - (b != 0);
    return a->key - b->key;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_sort(int *p)
{
    int valid=0;
    int count;
    int result;
    if(p) {
        count=p[1];
        if(count>0) valid=1;
    }
    result=valid;
    if(valid) qsort((void *)p[2],count,0x30,fs_charge_table_compare_key);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_copy(Table_2789b0 *dest, Table_2789b0 *src)
{
    int i = -1;
    Entry2 *item;
    int count;

    if (dest) {
        count = src->count;
        for (i = 0; i < count; ++i) {
            if (!(item = (Entry2 *)fs_charge_table_get_at((Table *)src, i))) break;
            dest->entries[i] = *item;
        }
        dest->count = i;
    }
    return i;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_copy_results(int *dst, const int *src)
{
    int ok = 0;
    int result;
    if (dst && src) ok = 1;
    result = ok;
    if (ok) {
        dst[7] = src[7];
        dst[8] = src[8];
        dst[9] = src[9];
        dst[10] = src[10];
        dst[11] = src[11];
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_match_results(void *table, void *list, int mask)
{
    int count, index;
    void *match = 0;
    Record *record;
    int a, b, c, d, e;
    count = 0;
    index = 0;
    while ((record = (Record *)fs_charge_table_get_at((Table *)list, index)) != 0) {
        a = record->fields[0];
        b = record->fields[1];
        c = record->fields[2];
        d = record->fields[3];
        e = record->fields[4];
        match = (void *)fs_charge_table_find((Table_2789b0 *)table, record->key, (!(mask & 1) ? 0 : &a), (!(mask & 2) ? 0 : &b),
                             (!(mask & 4) ? 0 : &c), (!(mask & 8) ? 0 : &d), (!(mask & 16) ? 0 : &e));
        if (match) {
            fs_charge_table_copy_results((int *)record, match);
            ++count;
        } else {
            record->results[0] = 0;
            record->results[1] = 0;
            record->results[2] = 0;
            record->results[3] = 0;
            record->results[4] = 0;
        }
        ++index;
    }
    return count;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_get_count(S *p) { int r; if (p) r=p->b; else r=-1; return r; }
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_find_number(int a,int b,int c,int d,int e,int f,int g)
{
    int *p;
    int result=-1;
    p=0;
    p=(int *)fs_charge_table_find((Table_2789b0 *)a,b,(const int *)c,(const int *)d,(const int *)e,(const int *)f,(const int *)g);
    if(p) result=p[6];
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_read_at(char *arg0, int arg1, int *arg2, int *arg3, int *arg4, int *arg5, int *arg6, int *arg7)
{
    const int *puVar1;
    int iVar2;

    iVar2 = -1;
    puVar1 = (const int *)fs_charge_table_get_at((Table *)arg0,arg1);
    if (puVar1 != (int *)0x0) {
        iVar2 = puVar1[6];
        if (arg2 != 0) {
            *arg2 = *puVar1;
        }
        if (arg3 != 0) {
            *arg3 = puVar1[1];
        }
        if (arg4 != 0) {
            *arg4 = puVar1[2];
        }
        if (arg5 != 0) {
            *arg5 = puVar1[3];
        }
        if (arg6 != 0) {
            *arg6 = puVar1[4];
        }
        if (arg7 != 0) {
            *arg7 = puVar1[5];
        }
    }
    return iVar2;
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_get_params(int arg0,int arg1,int *arg2,int *arg3,int *arg4,int *arg5,int *arg6,
                        int *arg7)
{
    const int *puVar1;

    puVar1 = (const int *)fs_charge_table_find_index((Table_2789b0 *)arg0,arg1);
    if (puVar1 != (int *)0x0) {
        if (arg2 != 0) {
            *arg2 = *puVar1;
        }
        if (arg3 != 0) {
            *arg3 = puVar1[1];
        }
        if (arg4 != 0) {
            *arg4 = puVar1[2];
        }
        if (arg5 != 0) {
            *arg5 = puVar1[3];
        }
        if (arg6 != 0) {
            *arg6 = puVar1[4];
        }
        if (arg7 != 0) {
            *arg7 = puVar1[5];
        }
    }
    return (int)(puVar1 != (int *)0x0);
}
#pragma optimization_level reset

#pragma optimization_level 0
int fs_charge_table_get_results(void *table, int key, int *a, int *b, int *c, int *d, int *e)
{
    Entry2 *item = fs_charge_table_find_index((Table_2789b0 *)table, key);
    if (item) {
        if (a) *a = item->a;
        if (b) *b = item->b_20;
        if (c) *c = item->c_24;
        if (d) *d = item->d_28;
        if (e) *e = item->e_2c;
    }
    return item != 0;
}
#pragma optimization_level reset
