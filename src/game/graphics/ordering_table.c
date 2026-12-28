/* graphics/ordering_table: 0x001d8c90 to 0x001d8f70. The grouping is likely. */

#include "game/graphics/ordering_table.h"

typedef struct {
    unsigned char pad0[3];
    unsigned char f3;
    unsigned char pad4[0xC];
} Entry;
typedef struct {
    int f0;
    Entry *entries;
    int f8;
    int fc;
    int f10;
    unsigned int f14;
    int f18;
    int f1c;
} Hash;
typedef struct Node {unsigned short id;unsigned char tag,pad; struct Node *next;int x,y;} Node;
typedef struct Table {Node *base;int n,shift,pad[3];unsigned mask;} Table;
struct E { int a,b,c,d; };
 struct S { struct E *p; int a,shift,b,c,d,mask; };
typedef struct Node_1d8dc0 { int a; struct Node_1d8dc0 *next; int b,c; } Node_1d8dc0;
 typedef struct { int a; Node_1d8dc0 *p; int b[3]; unsigned count; } Pool;
typedef struct {
    char data[0x10];
} Item;
typedef struct {
    Item *a;
    Item *b;
    int f8;
    int fC;
    int count;
    int total;
} Pool_1d8e00;

extern void SyncDCache(Item *, Item *);
extern void memset(void *, int, int);
extern void ordering_table_link_buckets(Pool *pool);
extern void ordering_table_sort_high(Pool_1d8e00 *input);
extern Node_1d8dc0 ordering_table_end_tag;

void ordering_table_init(Hash *arg0, int arg1, char *arg2, int arg3, Entry *arg4) {
    Entry *e;
    unsigned int power, first_mask, second_power, combined_power;
    int combined_shift;
    unsigned int one;
    unsigned int i;
    arg0->f0 = (int)arg2;
    arg0->entries = arg4;
    one = 1;
    arg0->f8 = arg1;
    power = one << arg1;
    arg0->fc = arg3;
    arg0->f10 = power;
    first_mask = power - one;
    combined_shift = arg1 + arg3;
    second_power = one << arg3;
    arg0->f14 = second_power;
    combined_power = one << combined_shift;
    arg0->f18 = first_mask;
    arg0->f1c = (combined_power - one) - arg0->f18;
    memset(arg0->entries, 0, arg0->f14 * 0x10);
    e = arg0->entries;
    for (i = 0; i < arg0->f14; i++, e++) {
        e->f3 = 0x20;
    }
    ordering_table_clear((unsigned char *)arg0);
}

void ordering_table_clear(unsigned char * object0)
{
    int value0;
    int value1;

    value0 = *(int *)(object0 + 16);
    value1 = *(int *)(object0);
    memset((void *)value1, 0, ((unsigned)value0 << 4));
}

void ordering_table_insert(Table *t,unsigned key,Node *n){
 Node *slot=&t->base[key&t->mask];
 n->tag=key>>t->shift;
 n->next=slot->next;
 slot->next=n;
}

 void ordering_table_insert_packet(struct S *s, unsigned int x, char *v, char *out) { struct E *p=&s->p[x&s->mask]; out[2]=x>>s->shift; *(int *)(out+4)=p->b; p->b=(int)v; }

void ordering_table_link_buckets(Pool *pool) { unsigned n; Node_1d8dc0 *p; unsigned i; n=pool->count-1; i=0; p=pool->p; goto test; loop: ++i; p->next=p+1; ++p; test: if(i<n) goto loop; p->next=&ordering_table_end_tag; }

void ordering_table_sort_high(Pool_1d8e00 *input)
{
    Pool_1d8e00 *p;
    Item *destination;
    Item *source;
    int count;
    int i;
    Item *cur;
    Item *next;
    int offset;

    count = input->count;
    destination = input->b;
    source = input->a;

    if ((i = count - 1) >= 0) {
        offset = i * sizeof(Item);
        do {
        cur = (Item *)ordering_table_get_link((int *)((Item *)((unsigned int)source + offset)));
        if (cur != 0) {
            do {
                next = (Item *)ordering_table_get_link((int *)cur);
                ordering_table_insert_high((int)destination, (int)cur);
                cur = next;
            } while (next != 0);
        }
            --i;
            offset -= sizeof(Item);
        } while (i >= 0);
    }
    p = input;
    SyncDCache(destination, destination + p->total);
}

void ordering_table_insert_high(int arg0,int arg1)
{
    int iVar1;
    int iVar2;

    iVar1 = ordering_table_get_high_key((unsigned char *)arg1);
    iVar2 = arg0 + iVar1 * 0x10;
    iVar1 = ordering_table_get_next((int *)iVar2);
    ordering_table_set_next((int *)arg1,iVar1);
    ordering_table_set_next((int *)iVar2,arg1);
}

/* Signature provisional. */ void ordering_table_set_next(int *p, int x) { p[1] = x; }

/* Signature provisional. */ int ordering_table_get_next(int *p) { return p[1]; }

/* Signature provisional. */ int ordering_table_get_high_key(unsigned char *p) { return p[2]; }

/* Signature provisional. */ int ordering_table_get_link(int *p) { return p[1]; }

void ordering_table_finish(int arg0)
{
    ordering_table_link_buckets((Pool *)arg0);
    ordering_table_sort_high((Pool_1d8e00 *)arg0);
    ordering_table_clear((unsigned char *)arg0);
}
