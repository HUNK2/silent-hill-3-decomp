/* map/map_draw_records: 0x001b0020 to 0x001b07d0. The grouping is likely. */

#include "game/map/map_draw_records.h"
#include "game/map/map_vu_program.h"

typedef struct Node2 Node2;
typedef struct Entry Entry;

typedef struct Node { int u0, u4, u8; struct Node *next; int u10; signed char u14; unsigned char pad[0x90 - 0x15]; } Node;
typedef struct { int used_count, u4, u8; Node *free_head; Node materials[200]; } Pool;
struct Node2 {
    int fields[3];
    Node2 *next;
    int value;
    unsigned char active;
    __int128 data[4];
    unsigned char spare[20];
    float first;
    unsigned char opaque[8];
    float second;
    float third;
    float fourth;
    float fifth;
};
typedef struct Node_1b03b0 { int dma_tag; struct Node_1b03b0 *next; unsigned char pad[0x70 - 8]; } Node_1b03b0;
typedef struct { int used_count, u4, list; Node_1b03b0 *free_head; Node_1b03b0 records[32]; } Pool_1b03b0;
/* Entry layout follows the two aligned packet words and free-list link. */
typedef union { __int128 all; unsigned int words[4]; } Quad;
/* Link record and configuration fields are inferred from the original offsets. */
struct Entry {
    unsigned int state;
    Entry *next;
    short kind;
    short flags;
    short subtype;
    short mode;
    Quad first;
    Quad second;
    char reserved30[0x10];
    int first_40;
    int second_44;
    char other[24];
    float scaled;
    float start;
    float half;
    float step;
};
typedef struct ScriptNode {
    int a;
    int b;
    struct ScriptNode *next;
    Entry *value;
} ScriptNode;
typedef struct { char pad[0x50]; float a,b,c,d,e,f,g,h; } S;

extern Node2 *background_material_alloc(void);
extern Node2 *background_material_free(Node2 *node);
extern Entry *background_transparent_record_alloc(void);
static void background_transparent_record_free(Entry *node);
extern void map_vu_set_list_builder(void *);
extern Entry *background_transparent_record_list;
extern Entry *background_transparent_record_free_head;
extern Node2 *background_material_free_head;

void background_material_init_pool(void) {
    extern Pool background_material_count;
    int i;
    background_material_count.used_count = 0;
    background_material_count.u8 = 0;
    background_material_count.free_head = &background_material_count.materials[0];
    for (i = 0; i < 0xc7; i++) {
        background_material_count.materials[i].next = &background_material_count.materials[i + 1];
        background_material_count.materials[i].u10 = 0;
        background_material_count.materials[i].u14 = 0;
    }
    background_material_count.materials[0xc7].next = 0;
    background_material_count.materials[0xc7].u10 = 0;
    background_material_count.materials[0xc7].u14 = 0;
}

Node2 *background_material_alloc(void)
{
    Node2 *node = background_material_free_head;
    if (node) {
        background_material_free_head = node->next;
        node->data[0] = 0;
        node->data[1] = 0;
        node->data[2] = 0;
        node->data[3] = 0;
        node->third = 250.0f;
        node->fourth = 1.0f;
        node->fifth = 0.5f;
        node->first = 1.0f;
        node->second = 1.0f;
    } else {
        node = 0;
    }
    return node;
}

void *background_material_create(char *arg0, unsigned short arg1, unsigned short arg2, unsigned char arg3, unsigned char arg4, unsigned char arg5)
{
    extern int background_material_count;
    Node2 *node = background_material_alloc();
    int iVar1 = (int)node;

    *(int *)(iVar1 + 0xc) = (int)arg0;
    background_material_count = background_material_count + 1;
    *(unsigned short *)(iVar1 + 4) = arg1;
    *(unsigned short *)(iVar1 + 6) = arg2;
    *(unsigned char *)(iVar1 + 0x22) = arg4;
    *(unsigned char *)(iVar1 + 0x23) = arg3;
    *(unsigned char *)(iVar1 + 0x5e) = arg5;
    *(unsigned char *)(iVar1 + 0x18) = arg4;
    *(unsigned char *)(iVar1 + 0x17) = arg3;
    *(unsigned char *)(iVar1 + 0x19) = arg5;
    map_vu_set_list_builder(node);
    return node;
}

/* Signature provisional. */ char * background_material_get_vu_data(char *p) { return p + 0x60; }

Node2 *background_material_free(Node2 *node)
{
    extern int background_material_count;
    if (node == 0)
        return 0;
    {
        Node2 *next = node->next;
        Node2 *previousHead = background_material_free_head;
        background_material_free_head = node;
        node->next = previousHead;
        node->active = 0;
        node->value = 0;
        --background_material_count;
        return next;
    }
}

void background_material_free_list(Node2 *node)
{
    for (; node != 0; node = background_material_free(node)) {
    }
}

void background_transparent_record_init_pool(void) {
    extern Pool_1b03b0 background_transparent_record_count;
    int i;
    background_transparent_record_count.used_count = 0;
    background_transparent_record_count.list = 0;
    background_transparent_record_count.free_head = &background_transparent_record_count.records[0];
    for (i = 0; i < 0x1f; i++) {
        background_transparent_record_count.records[i].next = &background_transparent_record_count.records[i + 1];
    }
    background_transparent_record_count.records[0x1f].next = 0;
}

Entry *background_transparent_record_alloc(void)
{
    Entry *entry = background_transparent_record_free_head;
    if (entry) {
        background_transparent_record_free_head = entry->next;
        entry->state = 0x10000001;
        entry->first.all = 0;
        entry->first.words[3] = 0x10000000;
        entry->second.all = 0;
        entry->second.words[0] = 0x70000000;
    } else {
        entry = 0;
    }
    return entry;
}

Entry *background_transparent_record_create(int kind, int subtype, const float *data)
{
    extern int background_transparent_record_count;
    Entry *node = background_transparent_record_alloc();
    node->next = background_transparent_record_list;
    background_transparent_record_list = node;
    node->kind = kind;
    node->subtype = subtype;
    map_vu_get_transparent_offsets(kind, subtype, &node->first_40, &node->second_44);
    if (subtype == 2 || kind == 6) {
        node->scaled = data[1] * 0.01f;
        node->start = data[0];
        node->half = 0.5f;
        node->step = 0.01f;
    }
    ++background_transparent_record_count;
    return node;
}

static void background_transparent_record_free(Entry *node)
{
    extern int background_transparent_record_count;
    unsigned current = (unsigned)background_transparent_record_list;
    if (!current)
        return;
    {
        Entry *previous;
        unsigned next;
        while ((next = (unsigned)((Entry *)current)->next) != 0 &&
               current != (unsigned)node) {
            previous = (Entry *)current;
            current = next;
            if (next != (unsigned)node)
                continue;
            previous->next = node->next;
            --background_transparent_record_count;
            node->next = background_transparent_record_free_head;
            background_transparent_record_free_head = node;
            return;
        }
    }
    {
        Entry *head = background_transparent_record_free_head;
        if (head != node) {
            Entry *successor = node->next;
            int count = background_transparent_record_count;
            background_transparent_record_list = successor;
            background_transparent_record_count = count - 1;
            node->next = head;
            background_transparent_record_free_head = node;
        }
    }
}

void background_transparent_free_list_records(ScriptNode *entry)
{
    while (entry->a != -1 || entry->b != -1) {
        if (entry->a == -1) {
            ++entry;
        } else {
            background_transparent_record_free(entry->value);
            entry = entry->next;
        }
    }
}

/* Signature provisional. */ char * background_transparent_record_get_layout(char *p) { return p + 0x40; }

/* Signature provisional. */ char * background_transparent_record_get_ramp(char *p) { return p + 0x50; }

void background_transparent_record_update_all(int unused1)
{
    int iVar1;

    for (iVar1 = ((int)background_transparent_record_list); iVar1 != 0; iVar1 = *(int *)(iVar1 + 4)) {
        map_vu_list_transparent((void *)iVar1, 0);
    }
}

void background_transparent_record_set_ramp(S *p) { float v; p->a=p->e; p->b=p->f; v=p->b/(p->g-p->h); p->d=v; p->c=-v*p->h; }
