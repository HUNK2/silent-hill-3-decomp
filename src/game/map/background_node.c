/* map/background_node: 0x001afa40 to 0x001affe0. The grouping is likely. */

#include "game/map/background_node.h"
#include "game/lighting/background_light.h"
#include "game/map/background_model.h"
#include "game/map/map_vu_program.h"

typedef struct Node Node;

struct Node {
    Node *next;
    unsigned char pad[860];
};
typedef struct { Node *head; } PoolHead;
/* Upload three blocks and issue a VU program call. */
typedef union { __int128 data; unsigned word[4]; unsigned long long half[2]; } Tag;
typedef struct { Tag nodes[0x870]; unsigned count; } Queue;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: background_node_find_packet @ 0x001afda0 (52 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 1de0805dbd5c5becbd15c8bcdfc67c426c89283fca4234cbcb3363ba4cfb5e3a
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
struct Node19 { struct Node19 *next; int pad; int id; int pad2; int data; };
/* List field meanings are provisional. */
typedef struct Node_1afde0 Node_1afde0;
struct Node_1afde0 {
    Node_1afde0 *next;
    int first;
    int second;
};
/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Callback return and parameter types need independent confirmation. */
typedef void (*Callback)(int, int);

extern void sceVu0InversMatrix(unsigned char *, unsigned char *);
extern void sceVu0CopyMatrix(unsigned char *, unsigned char *);
extern Node *background_node_alloc(void);
extern Node_1afde0 *background_node_find(Node_1afde0 *node, int first, int second);
extern Node *background_node_free(Node *node);
extern int background_node_count;
extern Node *background_node_free_head;

void background_node_init_pool(void) {
    extern Node background_node_pool[40];
    int i;
    background_node_count = 0;
    background_node_free_head = &background_node_pool[0];
    for (i = 0; i < 0x27; i++) {
        background_node_pool[i].next = &background_node_pool[i + 1];
    }
    background_node_pool[0x27].next = 0;
}

static inline Node *get_head(unsigned base, unsigned offset)
{
    return ((PoolHead *)(base + offset))->head;
}
Node *background_node_alloc(void)
{
    extern unsigned char background_node_pool[];
    unsigned offset, base;
    unsigned address = (unsigned)get_head(base = (unsigned)background_node_pool, offset = 0x870c);
    if (address)
        background_node_free_head = ((Node *)address)->next;
    else
        address = 0;
    return (Node *)address;
}

/* Signature provisional. */ char * background_node_get_matrix_tag(char *p) { return p + 0x40; }

/* Signature provisional. */ char * background_node_get_light_tag(char *p) { return p + 0x20; }

Tag *background_node_create(char *value)
{
    extern Queue background_node_pool;
    Tag *p = (Tag *)background_node_alloc();
    Queue *q = &background_node_pool;
    p[0].word[0] = (int)value;
    ++q->count;
    p[1].word[0] = 0x10000000;
    p[1].word[2] = 0x10000000;
    p[1].word[3] = 0x01000101;
    p[2].word[0] = 0x30000021;
    p[2].word[1] = (unsigned)(p + 14) & 0x7fffffff;
    p[2].word[2] = 0;
    p[2].word[3] = 0;
    p[2].word[3] = 0x6c210016;
    p[3].word[0] = 0x30000002;
    p[3].word[1] = (unsigned)(p + 47) & 0x7fffffff;
    p[3].word[2] = 0;
    p[3].word[3] = 0;
    p[3].word[3] = 0x6c020039;
    p[4].word[0] = 0x30000004;
    p[4].word[1] = (unsigned)(p + 6) & 0x7fffffff;
    p[4].word[2] = 0;
    p[4].word[3] = 0;
    p[4].word[3] = 0x6c040000;
    p[4].word[2] = q->count | 0x07000000;
    p[5].data = 0;
    p[5].word[0] = 0x60000000;
    p[5].word[2] = map_vu_get_node_entry() | 0x14000000;
    p[5].word[3] = 0x11000000;
    p[49].word[2] = 0;
    p[0].word[3] = 0;
    return p;
}

/* Field types and callback signatures are inferred from register use. */

unsigned char * background_node_write_call(int arg0, unsigned char * object1)
{
    *(int *)(object1) = 0x50000000;
    *(int *)(object1 + 4) = (arg0 + 16);
    *(int *)(object1 + 8) = 0;
    *(int *)(object1 + 12) = 0;
    *(__int128 *)(object1 + 16) = 0;
    *(int *)(object1 + 16) = 0x70000000;
    return (object1 + 0x20);
}

#define true 1
#define false 0
void *background_node_find_packet(struct Node19 *a0, int a1) {
    while (a0 != NULL) {
        if (a0->id == a1) return &a0->data;
        a0 = a0->next;
    }
    return NULL;
}
#undef true
#undef false

Node_1afde0 *background_node_find(Node_1afde0 *node, int first, int second)
{
    while (node) {
        if (node->first == first && node->second == second) return node;
        node = node->next;
    }
    return 0;
}

void *background_node_find_by_type(int arg0, int arg1)
{
    int uVar1;
    int lVar2;
    int iVar3;

    iVar3 = 0;
    do {
        uVar1 = background_get_nodes(iVar3);
        lVar2 = (int)background_node_find((Node_1afde0 *)uVar1,arg0,arg1);
        if (lVar2 != 0) {
            return (void *)lVar2;
        }
        iVar3 = iVar3 + 1;
    } while (iVar3 < 4);
    return 0;
}

void background_node_apply_matrix(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 0x314);
    if (value0 != 0) {
        sceVu0CopyMatrix((object0 + 0x60), (object0 + 0x320));
        sceVu0InversMatrix((object0 + 0xa0), (object0 + 0x320));
        *(int *)(object0 + 0x314) = 0;
    }
}

void background_node_update_all(int arg0)
{
    for (; (int *)arg0 != (int *)0x0; arg0 = *(int *)arg0) {
        if (*(Callback *)(arg0 + 0xc) != (Callback )0x0) {
            (**(Callback *)(arg0 + 0xc))(arg0,0);
        }
        *(int *)(arg0 + 0x318) = 1;
        background_node_apply_matrix((unsigned char *)arg0);
        background_light_set_all((void *)((int)(arg0 + 0x60)), (void *)((int)(arg0 + 0xa0)), (void *)((int)(arg0 + 0xe0)));
    }
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void background_node_clear_updated(int *arg0)
{
    for (; arg0 != (int *)0x0; arg0 = (int *)*arg0) {
        arg0[0xc6] = 0;
    }
}

static inline Node *get_head_1aff90(unsigned base, unsigned offset)
{
    return *(Node **)(base + offset);
}
Node *background_node_free(Node *node)
{
    extern Node *background_node_pool[];
    Node *next, *head;
    unsigned base;
    unsigned offset;
    if (!node)
        return 0;
    next = node->next;
    head = get_head_1aff90(base = (unsigned)background_node_pool, offset = 0x870c);
    background_node_free_head = node;
    node->next = head;
    --background_node_count;
    return next;
}

void background_node_free_list(Node *node)
{
    for (; node != 0; node = background_node_free(node)) {
    }
}
