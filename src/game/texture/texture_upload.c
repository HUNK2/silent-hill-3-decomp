/* texture/texture_upload: 0x001b5030 to 0x001b6310. The grouping is well supported. */

#include "basic.h"
#include "game/texture/texture_upload.h"
#include "game/graphics/dma_server.h"
#include "game/graphics/transfer_channels.h"

typedef struct Node2 Node2;

/* Provisional free and active lists with two sentinels. */
typedef struct Node Node;
struct Node {
    unsigned short id, tag;
    char header[20];
    Node *prev, *next;
    char work[0x470];
};
typedef struct {
    unsigned short counts[16];
    Node free_list, active_list;
    char state[16];
    Node records[96];
} Lists;
typedef struct Node_1b54f0 {
    unsigned char pad[0x18];
    struct Node_1b54f0 *prev;
    struct Node_1b54f0 *next;
} Node_1b54f0;
typedef struct ListHolder {
    unsigned char pad0[0x20];
    Node_1b54f0 free_head;
    unsigned char pad1[0x4b0 - 0x20 - sizeof(Node_1b54f0)];
    Node_1b54f0 active_head;
} ListHolder;
typedef struct Node_1b5550 {
    unsigned char pad0[0x2];
    volatile unsigned short f2;
    unsigned char pad4[0x14];
    struct Node_1b5550 *volatile prev;
    struct Node_1b5550 *volatile next;
} Node_1b5550;
/* Inferred DMA packet cursor, texture and GS command layouts.
 * Assumes palette headers provide at most sixteen sets of entries. */

typedef union { __int128 q; u64 d[2]; unsigned w[4]; } Tag;
#define DMA(t,n) do { (t).w[0]=0x10000000|(n); (t).w[1]=0; (t).w[2]=0; (t).w[3]=0; } while(0)
#define HEADER(t,n) do { (t).w[3]=0; (t).w[2]=14; (t).w[1]=0x10000000; (t).w[0]=0x8000|(n); } while(0)
#define STATE(t,r,v) do { (t).d[1]=(r); (t).d[0]=(v); } while(0)
#define IMAGE(t,n) do { (t).w[3]=0; (t).w[2]=0; (t).w[1]=0x8000000; (t).w[0]=0x8000|(n); } while(0)
#define REF(t,n,a) do { (t).w[0]=0x30000000|(n); (t).w[1]=(a)&0x7fffffff; (t).w[2]=0; (t).w[3]=0; } while(0)
typedef struct {
    unsigned data[2];
    unsigned short w,h;
    unsigned char id,extra,pw,ph;
    unsigned bytes,other;
    unsigned char src,fmt,half,unused,tw,th;
} Image;
typedef struct {
    unsigned short flags,index,other,slot,count;
    char unknown[10];
    void *parent;
    char state[8];
    Image *tex,*pal;
    unsigned char *pixels,*colors;
    Tag primary[4],entries[48],upload[18];
} Record;
#define END(t) do { (t).w[0]=0x70000000; (t).w[1]=0; (t).d[1]=0; } while(0)
typedef struct {
    char header[0x50];
    char common[0x20];
    struct { char cell[3][16]; } row[];
} Table;
typedef struct { char h[16]; unsigned char d[]; } S;
/* Resource table and channel result layout are provisional. */
typedef struct { int data[3], result, index; char rest[0x35c], scratch[]; } Resource;
struct Node2 {
    int flag;
    int a;
    int b;
    Node2 *next;
};
typedef struct {
    unsigned char history_nodes[0x640];
    unsigned char *slots[8];
} Registry;
typedef struct {
    char history_nodes[0x640];
    Node2 *history_heads[5];
} Pool;

extern void *memset(void *, int, unsigned);
extern void *texture_create(Image *image, Image *palette, void *parent, unsigned short index);
extern Node_1b54f0 *texture_pool_take(ListHolder *arg0);
extern void texture_build_packets(Record *r,Image *tex,Image *pal,void *parent,unsigned short index);
extern int texture_set_slot_address(Resource *, unsigned, int);
static void texture_slot_history_free(Node2 *p);
static unsigned char * texture_slot_history_add(int arg0, int arg1, int arg2);
extern unsigned char texture_upload_empty_dma_tag[];
extern int texture_slot_history_last_node_next;
extern int texture_slot_history_head_1;
extern int texture_slot_history_head_2;
extern int texture_slot_history_head_3;
extern int texture_slot_history_head_4;
extern int texture_slot_history_sequence;
extern int texture_slot_cache_last_slot;
extern unsigned char texture_reserved_channel_transfer_ids[];
extern Lists texture_pool;
extern short texture_pool_unreachable_id_count;
extern short texture_pool_id_5000_6000_count;
extern short texture_pool_other_id_count;
extern short texture_pool_in_use_count;
extern short texture_pool_id_5000_7000_count;
extern short texture_pool_id_c000_e000_count;
extern Node_1b5550 texture_pool_free_list;
extern int texture_pool_created_count;
extern unsigned short texture_pool_id_d000_count;
extern int texture_pool_busy_depth;
extern Node2 *texture_slot_history_free_list;

void texture_pool_init(void)
{
    int i;
    memset(&texture_pool, 0, sizeof(texture_pool));
    /* The provisional first previous link points before pool, is never dereferenced and is replaced below. */
    for (i = 0; i < 96; ++i) {
        texture_pool.records[i].prev = &texture_pool.records[i - 1];
        texture_pool.records[i].next = &texture_pool.records[i + 1];
        texture_pool.records[i].id = i;
        texture_pool.records[i].tag = 0xffff;
    }
    texture_pool.records[0].prev = &texture_pool.free_list;
    texture_pool.records[95].next = &texture_pool.free_list;
    texture_pool.free_list.next = &texture_pool.records[0];
    texture_pool.free_list.prev = &texture_pool.records[95];
    texture_pool.active_list.prev = &texture_pool.active_list;
    texture_pool.active_list.next = &texture_pool.active_list;
    texture_pool.counts[0] =
    texture_pool.counts[1] =
    texture_pool.counts[2] =
    texture_pool.counts[3] =
    texture_pool.counts[4] =
    texture_pool.counts[5] =
    texture_pool.counts[6] =
    texture_pool.counts[7] =
    texture_pool.counts[8] =
    texture_pool.counts[9] =
    texture_pool.counts[10] =
    texture_pool.counts[11] =
    texture_pool.counts[12] =
    texture_pool.counts[13] =
    texture_pool.counts[14] =
    texture_pool.counts[15] = 0;
    texture_slot_cache_init();
}

void *texture_create(Image *image, Image *palette, void *parent, unsigned short index) {
    extern char texture_pool_alt[];
    void *n;
    int id;
    int active;
    int total;
    texture_pool_busy_depth++;
    n = (void *)texture_pool_take((ListHolder *)texture_pool_alt);
    texture_build_packets((Record *)n, image, palette, parent, index);
    active = texture_pool_in_use_count + 1;
    total = texture_pool_created_count + 1;
    texture_pool_in_use_count = active;
    texture_pool_created_count = total;
    id = index;
    switch (id & 0xf000) {
    case 0x5000:
    case 0x6000:
    case 0x7000:
        if (id >= 0x7000) {
            (*(short *)texture_pool_alt)++;
        } else if (id <= 0x1b57 && id > 0x1770) {
            texture_pool_unreachable_id_count++;
        } else {
            texture_pool_id_5000_6000_count++;
        }
        texture_pool_id_5000_7000_count++;
        break;
    case 0xc000:
    case 0xe000:
        texture_pool_id_c000_e000_count++;
        break;
    case 0xd000:
        texture_pool_id_d000_count++;
        break;
    default:
        texture_pool_other_id_count++;
        break;
    }
    texture_pool_busy_depth--;
    return n;
}

Node_1b54f0 *texture_pool_take(ListHolder *arg0) {
    Node_1b54f0 *active_head = &arg0->active_head;
    Node_1b54f0 *node = arg0->free_head.next;
    Node_1b54f0 *free_head = &arg0->free_head;

    if ((free_head != node) && (node != free_head)) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->next = active_head->next;
        node->prev = active_head;
        active_head->next->prev = node;
        active_head->next = node;
        return node;
    }
}

Node_1b5550 *texture_free(Node_1b5550 *n) {
    extern short texture_pool_alt;
    unsigned short id;
    Node_1b5550 *prev;
    Node_1b5550 *next;
    unsigned int headerAddress = (unsigned int)&texture_pool_free_list;
    Node_1b5550 *header = (Node_1b5550 *)headerAddress;
    texture_pool_busy_depth++;
    next = n->next;
    prev = n->prev;
    prev->next = next;
    prev = n->prev;
    next = n->next;
    next->prev = prev;
    n->prev = header;
    next = *(Node_1b5550 *volatile *)(headerAddress + 0x1c);
    n->next = next;
    next = *(Node_1b5550 *volatile *)(headerAddress + 0x1c);
    next->prev = n;
    *(Node_1b5550 *volatile *)(headerAddress + 0x1c) = n;
    if (n->f2 != 0xffff) {
        texture_pool_in_use_count--;
    }
    id = n->f2;
    switch (id & 0xf000) {
    case 0x5000:
    case 0x6000:
    case 0x7000:
        if (id >= 0x7000) {
            texture_pool_alt--;
        } else if (id <= 0x1b57 && id >= 0x1770) {
            texture_pool_unreachable_id_count--;
        } else {
            texture_pool_id_5000_6000_count--;
        }
        texture_pool_id_5000_7000_count--;
        break;
    case 0xd000:
        texture_pool_id_d000_count--;
        break;
    case 0xc000:
    case 0xe000:
        texture_pool_id_c000_e000_count--;
        break;
    default:
        texture_pool_other_id_count--;
        break;
    case 0xf000:
        break;
    }
    n->f2 = 0xffff;
    texture_pool_busy_depth--;
    return n;
}

void *texture_clone(unsigned char * object0, char *arg1)
{
    return texture_create(*(Image **)(object0 + 0x20), *(Image **)(object0 + 0x24), arg1,
                        *(unsigned short *)(object0 + 2));
}

void texture_build_packets(Record *r,Image *tex,Image *pal,void *parent,unsigned short index)
{
    unsigned width,height,fmt;
    Tag *p=r->upload;
    r->slot=0xffff;
    r->index=index;
    r->parent=parent;
    r->tex=tex;
    r->pal=pal;
    r->pixels=(unsigned char*)tex+tex->extra+48;
    r->colors=(unsigned char*)pal+48;
    width=tex->w>>(tex->half?1:0);
    height=tex->h>>tex->half;
    fmt=tex->fmt;
    DMA(p[0],7);
    HEADER(p[1],5);
    p[2].d[1]=0x62;
    p[2].w[1]=0xffff;
    p[2].w[0]=0;
    STATE(p[3],0x50,((u64)(width>>6)<<16)|((u64)tex->src<<24)|((u64)(width>>6)<<48)|((u64)tex->src<<56));
    STATE(p[4],0x51,0);
    p[5].d[1]=0x52;
    p[5].w[0]=width;
    p[5].w[1]=height;
    STATE(p[6],0x53,0);
    IMAGE(p[7],tex->bytes>>4);
    REF(p[8],tex->bytes>>4,(unsigned)r->pixels);
    if((fmt&0x13)==0x13 || (fmt&0x14)) {
        unsigned n,i,count;
        Tag *entry;
        DMA(p[9],6);
        HEADER(p[10],4);
        STATE(p[11],0x50,0x1000000010000ULL);
        STATE(p[12],0x51,0);
        p[13].d[1]=0x52;
        p[13].w[0]=pal->pw;
        p[13].w[1]=pal->ph;
        STATE(p[14],0x53,0);
        n=pal->data[0]>>4;
        IMAGE(p[15],n);
        REF(p[16],n,(unsigned)((unsigned char*)pal+48));
        END(p[17]);
        count=pal->id;
        r->count=count;
        entry=r->entries;
        for(i=0;i<count;i++) {
            HEADER(*entry,1);
            entry+=3;
        }
    } else {
        END(r->upload[9]);
        r->count=0;
    }
    HEADER(r->primary[0],3);
    STATE(r->primary[1],0x3f,0);
}

/* Signature provisional. */ void texture_set_pixels(int *p, int x) { p[253] = x; }

/* Signature provisional. */ void texture_set_palette(int *p, int x) { p[285] = x; }

/* Field types and callback signatures are inferred from register use. */

void texture_restore_pixels(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 0x28);
    *(int *)(object0 + 0x3f4) = value0;
}

/* Signature provisional. */ void texture_restore_palette(int *p) { p[0x474/4] = p[0x2c/4]; }

void *texture_get_register_entry(Table *table, int index, int type)
{
    switch (type) {
    case 0:
        return table->row[index].cell[0];
    case 1:
    default:
        return table->row[index].cell[1];
    case 2:
        return table->common;
    case 3:
        return table->row[index].cell[2];
    }
}

 unsigned texture_get_texture_function(S **p,unsigned i) { return p[9]->d[i]; }

/* v0 holds the transfer result. Callers may ignore this return value. */
int texture_upload(void *context, int option, int *result, int *slot)
{
    Resource *resource = context;
    unsigned index = texture_choose_slot((int)resource);
    volatile int transfer; /* Original uses a transient stack slot for the result. */
    int value;
    texture_set_slot_address(resource, index, option);
    transfer_channel_queue_lock(index);
    transfer = transfer_channel_upload(index, resource, resource->scratch);
    value = transfer;
    *result = value;
    *slot = index;
    resource->result = value;
    resource->index = index;
    return value;
}

int transfer_channel_queue_packet(void *arg, volatile int index, unsigned value)
{
    volatile int result;
    dma_server_queue_wait_channel(1, 2, index, 0);
    result = dma_server_queue_packet(1, arg);
    transfer_channel_queue_unlock(value);
    return result;
}

int texture_queue_empty_upload(unsigned index, unsigned step)
{
    volatile int result;
    transfer_channel_queue_lock(index);
    result = transfer_channel_upload(index, (void *)(step + index), (void *)step);
    return result;
}

void texture_reserve_slots(void)
{
    int uVar1;
    int iVar2;
    int iVar3;

    iVar3 = 4;
    iVar2 = 1;
    do {
        uVar1 = texture_queue_empty_upload(iVar2,(int)texture_upload_empty_dma_tag);
        iVar2 = iVar2 + 1;
        *(int *)((int)texture_reserved_channel_transfer_ids + iVar3) = uVar1;
        iVar3 = iVar3 + 4;
    } while (iVar2 < 5);
}

void texture_release_slots(void)
{
    int iVar1;
    int iVar2;

    iVar2 = 4;
    iVar1 = 1;
    do {
        transfer_channel_queue_packet(texture_upload_empty_dma_tag,*(int *)((int)texture_reserved_channel_transfer_ids + iVar2),iVar1);
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 4;
    } while (iVar1 < 5);
}

int texture_choose_slot(int arg0)
{
    return texture_slot_cache_choose(arg0, 5);
}

static void texture_slot_history_free(Node2 *p) {
     while (p) { Node2 *next = p->next; p->flag = 0; p->next = texture_slot_history_free_list; texture_slot_history_free_list = p; p = next; } }

static unsigned char * texture_slot_history_add(int arg0, int arg1, int arg2)
{
    unsigned char * value0;
    unsigned char * value1;
    int value2;

    value0 = ((unsigned char *)texture_slot_history_free_list);
    value1 = *(unsigned char * *)(value0 + 12);
    texture_slot_history_free_list = (Node2 *)(value1);
    *(int *)(value0) = arg2;
    *(short *)(value0 + 6) = arg1;
    value2 = texture_slot_history_sequence;
    texture_slot_history_sequence = (value2 + 1);
    *(short *)(value0 + 4) = (value2 + 1);
    *(int *)(value0 + 12) = arg0;
    return value0;
}

void texture_slot_cache_init(void) {
    extern Node2 texture_slot_cache[100];
    extern int texture_slot_history_heads;
    int i;
    texture_slot_history_heads = 0;
    texture_slot_history_head_1 = 0;
    texture_slot_history_head_2 = 0;
    texture_slot_history_head_3 = 0;
    texture_slot_history_head_4 = 0;
    texture_slot_history_free_list = &texture_slot_cache[0];
    for (i = 0; i < 0x63; i++) {
        texture_slot_cache[i].flag = 0;
        texture_slot_cache[i].next = &texture_slot_cache[i + 1];
    }
    texture_slot_history_last_node_next = 0;
    texture_slot_history_sequence = 0;
}

#pragma divbyzerocheck on
int texture_slot_cache_choose(int requestedKey, int count)
{
    extern Registry texture_slot_cache;
    extern unsigned char *texture_slot_history_heads[];
    int index;
    int offset;
    unsigned char **slot;
    int key = requestedKey;
    index = 0;
    if (!(0 < count))
        goto replace;
    offset = 0;
search:
    {
        Registry *entry = (Registry *)((unsigned char *)&texture_slot_cache + offset);
        unsigned char *node = entry->slots[0];
        if (node != 0 && *(int *)node == key) {
            slot = &texture_slot_history_heads[index];
            *slot = texture_slot_history_add((int)*slot, index, key);
            texture_slot_cache_last_slot = index;
            return index;
        }
    }
    ++index;
    offset += sizeof(*slot);
    if (index < count)
        goto search;
replace:
    index = (texture_slot_cache_last_slot + 1) % count;
    slot = &texture_slot_history_heads[index];
    *slot = texture_slot_history_add((int)*slot, index, key);
    texture_slot_cache_last_slot = index;
    return index;
}
#pragma divbyzerocheck reset

void texture_slot_cache_reset(void)
{
    extern Pool texture_slot_cache;
    int i = 0;
    int offset = 0;
    do {
        Pool *pool = (Pool *)((unsigned char *)&texture_slot_cache + offset);
        Node2 **slot = &pool->history_heads[0];
        texture_slot_history_free(*slot);
        ++i;
        *slot = 0;
        offset += sizeof(*slot);
    } while (i < 5);
    texture_slot_history_sequence = 0;
    texture_slot_cache_last_slot = -1;
}
