/* texture/texture_resource: 0x001c6b80 to 0x001c6f50. The grouping is likely. */

#include "game/texture/texture_resource.h"
#include "game/graphics/dma_server.h"
#include "game/graphics/transfer_channels.h"

typedef struct Node Node;

/* Initialize the free list of eight records. */
struct Node {
    unsigned char *data;
    int count;
    char reserved08[0x8];
    Node *next;
    Node *previous;
};
typedef struct {
    short used_count;
    unsigned char pad2[0xC2];
    Node *used_head;
    Node *used_tail;
    Node *free_list;
} Pool;

extern void debug_printf(const char *);
extern void memset(void *, int, int);
extern void *texture_create(unsigned char *, unsigned char *, Node *, int);
extern void *texture_free(void *);
extern unsigned char *texture_get_register_entry(void *, int, int);
extern int texture_upload(void *, int, unsigned char *, unsigned char *);
extern Node *texture_resource_alloc(void *unused1);
extern void texture_resource_free_node(Node *arg0);
extern const char texture_resource_old_texture_text[];
extern Pool texture_resource_pool_alt;
extern Node texture_resource_pool_records[];
extern int texture_resource_used_head;
extern Node *texture_resource_used_tail;
extern Node *texture_resource_free_list;

void texture_resource_init_pool(void)
{
    extern short texture_resource_pool;
    int i;
    Node *p;
    texture_resource_pool = 0;
    texture_resource_used_head = 0;
    texture_resource_free_list = texture_resource_pool_records;
    texture_resource_used_tail = 0;
    p = texture_resource_free_list;
    p->previous = 0;
    p->next = p + 1;
    for (i = 1; i < 8; ++i) {
        p[i].previous = p + i - 1;
        p[i].next = p + i + 1;
    }
    p[7].next = 0;
}

Node *texture_resource_alloc(void *unused1) {
    Pool *p = &texture_resource_pool_alt;
    Node *n = 0;
    if (p->free_list != 0) {
        n = p->free_list;
        p->free_list = n->next;
        if (p->free_list != 0) {
            p->free_list->previous = 0;
        }
        memset(n, 0, 0x18);
        if (p->used_tail == 0) {
            p->used_head = n;
        } else {
            p->used_tail->next = n;
        }
        n->previous = p->used_tail;
        n->next = 0;
        p->used_tail = n;
        p->used_count++;
    }
    return n;
}

void texture_resource_free_node(Node *arg0) {
    Pool *p = &texture_resource_pool_alt;
    if (p->used_head != 0 && p->used_tail != 0) {
        Node *prev = arg0->previous;
        Node *next = arg0->next;
        if (prev == 0) {
            p->used_head = next;
        } else {
            prev->next = next;
        }
        if (next == 0) {
            p->used_tail = prev;
        } else {
            next->previous = prev;
        }
        if (p->free_list != 0) {
            p->free_list->previous = arg0;
        }
        memset(arg0, 0, 0x18);
        arg0->previous = 0;
        arg0->next = p->free_list;
        p->free_list = arg0;
        p->used_count--;
    }
}

void texture_resource_reset(void)
{
    extern unsigned char texture_resource_pool[];
    memset(texture_resource_pool, 0, 0xd0);
    texture_resource_init_pool();
}

void texture_resource_release(int arg0)
{
    int iVar1;

    iVar1 = *(int *)((int)arg0 + 4);
    if ((int)iVar1 != 0) {
        if (*(unsigned short *)(iVar1 + 2) != 0xffff) {
            texture_free((void *)iVar1);
        }
        texture_resource_free_node((Node *)arg0);
    }
}

 void texture_resource_close(int arg0) { texture_resource_release(arg0); }

Node *texture_resource_open(unsigned header_address)
{
    extern Node *texture_resource_alloc(void *unused1);
    register unsigned char *data = (unsigned char *)header_address;
    Node *resource = texture_resource_alloc(data);
    int offset = *(int *)(data + 8);
    if (offset != 0x20)
        debug_printf(texture_resource_old_texture_text);
    else
        data += offset;
    resource->count = (int)texture_create(data, data + *(int *)(data + 0x14), resource, 0xc000);
    resource->data = data;
    return resource;
}

__int128 texture_resource_get_entry(unsigned char * object0, int arg1)
{
    int value0;
    unsigned char * result1;
    __int128 value3;

    value0 = *(int *)(object0 + 4);
    result1 = texture_get_register_entry((void *)value0, arg1, 1);
    value3 = *(__int128 *)(result1);
    return value3;
}

void texture_resource_upload(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 4);
    texture_upload((void *)value0, 0, (object0 + 8), (object0 + 12));
}

void texture_resource_queue_waits(char *arg0, int arg1)
{
    int iVar1;
    int iVar2;

    iVar1 = 0;
    if (0 < arg1) {
        iVar2 = 0;
        do {
            dma_server_queue_wait_channel(1,2,*(int *)(*(int *)(arg0 + iVar2) + 8),0);
            iVar1 = iVar1 + 1;
            iVar2 = iVar2 + 4;
        } while (iVar1 < arg1);
    }
}

void texture_resource_release_channels(char *arg0, int arg1)
{
    int iVar1;
    int iVar2;

    iVar1 = 0;
    if (0 < arg1) {
        iVar2 = 0;
        do {
            transfer_channel_queue_unlock(*(int *)(*(int *)(arg0 + iVar2) + 0xc));
            iVar1 = iVar1 + 1;
            iVar2 = iVar2 + 4;
        } while (iVar1 < arg1);
    }
}
