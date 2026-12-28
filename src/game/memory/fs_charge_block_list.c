/* memory/fs_charge_block_list: 0x00274260 to 0x002748e0. The grouping is likely. */

#include "game/memory/fs_charge_block_list.h"

typedef struct { int a; void *p; int b,c,d,e,f; } S;
/* EE varargs use 8-byte slots from the register save area before the stack arguments. */
typedef int (*Callback)(void *, void *, unsigned char *);
typedef struct { char pad[0x10]; char buffer[8]; int value; } S_274320;
 typedef int (*Callback_274320)(S_274320 *,void *,unsigned char *);
typedef struct { int reserved[4]; int first, second, third; } Record;
typedef struct Node {
    int limit, state;
    struct Node *next, *prev;
    int first, second, third;
} Node;
typedef struct { int count; Node *head, *tail; } List;
typedef int (*Compare)(Node *, Node *, unsigned char *);

extern int fs_charge_block_apply_va(S_274320 *p,Callback_274320 f,unsigned char *args);
extern int fs_charge_block_set_info(Node *node, const int *first, const int *second, const int *third);
extern int fs_charge_list_compare_default(Node *unused1, Node *unused2, unsigned char *unused3);
extern int fs_charge_list_add_from_head_va(List *list, Node *item, Compare compare, unsigned char *args);
extern int fs_charge_list_add_from_tail_va(List *list, Node *item, Compare compare, unsigned char *args);
extern Node *fs_charge_list_remove_from_head_va(List *list, const int *a, const int *b, const int *c, int *out, Compare compare, unsigned char *args);
extern Node *fs_charge_list_remove_from_tail_va(List *list, const int *a, const int *b, const int *c, int *out, Compare compare, unsigned char *args);

int fs_charge_list_init(int *p) { p[0]=0; p[1]=0; p[2]=0; return p != 0; }

int fs_charge_block_init(S *p,void *v,int n) { int ok=p!=0; if (ok) ok=v!=0; if (ok) ok=n>0; if (ok) { p->p=v; p->a=n; p->b=0; p->c=0; p->f=0; } return ok; }

int fs_charge_block_apply(void *a, Callback b, ...)
{
    extern int fs_charge_block_apply_va(void *, Callback, unsigned char *);
    unsigned char *args;
    int result;
    args = (unsigned char *)__builtin_next_arg(b) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    result = fs_charge_block_apply_va(a, b, args);
    return result;
}

int fs_charge_block_apply_va(S_274320 *p,Callback_274320 f,unsigned char *args) { int raw=f(p,p->buffer,args); int v=raw; if(v<0) v=0; p->value=v; return raw; }

int fs_charge_block_get_info(const Record *record, int *first, int *second, int *third)
{
    int valid = record != 0;
    if (valid) {
        if (first != 0)
            *first = record->first;
        if (second != 0)
            *second = record->second;
        if (third != 0)
            *third = record->third;
    }
    return valid;
}

int fs_charge_block_set_info(Node *node, const int *first, const int *second, const int *third)
{
    int valid = node != 0;
    if (valid) {
        if (first) node->first = *first;
        if (second) node->second = *second;
        if (third) {
            int value = *third;
            if (node->limit < value) value = node->limit;
            node->third = value;
        }
    }
    return valid;
}

/* Signature provisional. */ int fs_charge_list_get_count(int *p) { return p[0]; }

/* Signature provisional. */ int fs_charge_list_compare_default(Node *unused1, Node *unused2, unsigned char *unused3) { return 0; }

int fs_charge_list_add_from_head(int a, void *b, int c, ...)
{
    unsigned char *args;
    int result;
    args = (unsigned char *)__builtin_next_arg(c) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    result = fs_charge_list_add_from_head_va((List *)a, b, (int (*)(Node *, Node *, unsigned char *))c, args);
    return result;
}

int fs_charge_list_add_from_head_va(List *list, Node *item, Compare compare, unsigned char *args)
{
    extern int fs_charge_list_compare_default(Node *, Node *, unsigned char *);
    int index;
    Node *p;
    Node *neighbor;
    if (!item->next && !item->prev) {
        if (!compare) compare = fs_charge_list_compare_default;
        for (p = list->head, index = 0; p; p = p->next, ++index) {
            if (compare(item, p, args) <= 0) break;
        }
        if (!p && compare(item, p, args) > 0) {
            index = -1;
            goto done;
        }
        item->next = p;
        if (p) {
            neighbor = p->prev;
            p->prev = item;
        } else {
            neighbor = list->tail;
            list->tail = item;
        }
        item->prev = neighbor;
        if (neighbor) neighbor->next = item;
        else list->head = item;
        ++list->count;
    } else index = -1;
done:
    return index;
}

int fs_charge_list_add_from_tail(int a, void *b, int c, ...)
{
    unsigned char *args;
    int result;
    args = (unsigned char *)__builtin_next_arg(c) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    result = fs_charge_list_add_from_tail_va((List *)a, b, (int (*)(Node *, Node *, unsigned char *))c, args);
    return result;
}

int fs_charge_list_add_from_tail_va(List *list, Node *item, Compare compare, unsigned char *args)
{
    extern int fs_charge_list_compare_default(Node *, Node *, unsigned char *);
    int index;
    Node *p;
    Node *neighbor;
    if (!item->next && !item->prev) {
        if (!compare) compare = fs_charge_list_compare_default;
        for (p = list->tail, index = 0; p; p = p->prev, ++index) {
            if (compare(p, item, args) <= 0) break;
        }
        if (!p && compare(p, item, args) > 0) return -1;
        item->prev = p;
        if (p) {
            neighbor = p->next;
            p->next = item;
        } else {
            neighbor = list->head;
            list->head = item;
        }
        item->next = neighbor;
        if (neighbor) neighbor->prev = item;
        else list->tail = item;
        index = list->count - index;
        ++list->count;
    } else index = -1;
    return index;
}

int fs_charge_list_remove_from_head(int a, int b, int c, int d, int e, int f, ...)
{
    unsigned char *args;
    int result;
    args = (unsigned char *)__builtin_next_arg(f) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    result = (int)fs_charge_list_remove_from_head_va((List *)a, (int *)b, (int *)c, (int *)d, (int *)e, (int (*)(Node *, Node *, unsigned char *))f, args);
    return result;
}

Node *fs_charge_list_remove_from_head_va(List *list, const int *a, const int *b, const int *c,
                   int *out, Compare compare, unsigned char *args)
{
    extern int fs_charge_list_compare_default(Node *, Node *, unsigned char *);
    Node key;
    int index;
    Node *p;
    int result;
    fs_charge_block_set_info(&key, a, b, c);
    if (!compare) compare = fs_charge_list_compare_default;
    for (p = list->head, index = 0; p; p = p->next, ++index) {
        result = compare(&key, p, args);
        if (result < 0) p = 0;
        if (result <= 0) break;
    }
    if (p) {
        Node *next = p->next;
        Node *prev = p->prev;
        if (next) next->prev = prev;
        else list->tail = prev;
        if (prev) prev->next = next;
        else list->head = next;
        p->next = 0;
        p->prev = 0;
        --list->count;
    } else index = -1;
    if (out) *out = index;
    return p;
}

int fs_charge_list_remove_from_tail(int a, int b, int c, int d, int e, int f, ...)
{
    unsigned char *args;
    int result;
    args = (unsigned char *)__builtin_next_arg(f) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    result = (int)fs_charge_list_remove_from_tail_va((List *)a, (int *)b, (int *)c, (int *)d, (int *)e, (int (*)(Node *, Node *, unsigned char *))f, args);
    return result;
}

Node *fs_charge_list_remove_from_tail_va(List *list, const int *a, const int *b, const int *c,
                   int *out, Compare compare, unsigned char *args)
{
    extern int fs_charge_list_compare_default(Node *, Node *, unsigned char *);
    Node key;
    int index;
    Node *p;
    int result;
    int position;
    fs_charge_block_set_info(&key, a, b, c);
    if (!compare) compare = fs_charge_list_compare_default;
    for (p = list->tail, index = 0; p; p = p->prev, ++index) {
        result = compare(p, &key, args);
        if (result < 0) p = 0;
        if (result <= 0) break;
    }
    if (p) {
        Node *next = p->next;
        Node *prev = p->prev;
        if (next) next->prev = prev;
        else list->tail = prev;
        if (prev) prev->next = next;
        else list->head = next;
        p->next = 0;
        p->prev = 0;
        position = --list->count - index;
    } else position = -1;
    if (out) *out = position;
    return p;
}
