/* character/character_model_pool: 0x001d0890 to 0x001d0cb0. The grouping is likely. */

#include "game/character/character_model_pool.h"

typedef struct Node2 Node2;

/* Provisional pool layout. Unknown words represent unrecovered fields. */
typedef struct Node {
    unsigned flags;
    struct Node *prev, *next;
    unsigned unknown0c, state, unknown14[39];
} Node;
typedef struct {
    int capacity, used_count, used_list;
    Node *free_list, *active;
    unsigned unknown14[3];
    Node records[32];
} Pool;
/* Free and active list layout inferred from pointer accesses. */
struct Node2 {
    int id;
    int previous;
    Node2 *next;
};

extern int debug_printf(const char *, ...);
extern char character_model_new_text[];
extern Pool character_model_pool;
extern int character_model_used_count;
extern Node2 *character_model_used_list;
extern Node2 *character_model_free_list;

void character_model_init_pool(void)
{
    int i;
    character_model_pool.used_count = 0;
    character_model_pool.used_list = 0;
    character_model_pool.capacity = 32;
    character_model_pool.records[0].next = &character_model_pool.records[1];
    character_model_pool.active = 0;
    character_model_pool.records[0].prev = 0;
    character_model_pool.records[31].next = 0;
    for (i = 1; i < 31; ++i) {
        character_model_pool.records[i].prev = &character_model_pool.records[i - 1];
        character_model_pool.records[i].next = &character_model_pool.records[i + 1];
        character_model_pool.records[i].flags = 0;
        character_model_pool.records[i].state = 0;
    }
    character_model_pool.free_list = &character_model_pool.records[0];
}

Node2 *character_model_find_or_add(int id)
{
    Node2 *node = character_model_free_list;
    Node2 *previous = 0;
    Node2 *head;
    Node2 *current;

    if (node != 0) {
        character_model_free_list = node->next;
    }
    current = character_model_used_list;
    head = current;
    for ( ; current && current->id < id; current = current->next) {
        previous = current;
    }

    if (current && current->id == id) {
        character_model_free_list = node;
        return current;
    }

    if (head) {
        if (!current) {
            previous->next = node;
            node->next = 0;
        } else if (!previous) {
            node->next = head;
            character_model_used_list = node;
        } else {
            previous->next = node;
            node->next = current;
        }
    } else {
        character_model_used_list = node;
        node->next = 0;
    }
    character_model_used_count++;
    debug_printf(character_model_new_text, id);
    node->id = id;
    return node;
}

Node2 *character_model_find(int id) {
     Node2 *p; for (p = character_model_used_list; p && p->id != id; p = p->next) {} return p; }

/* The caller passes an element of the active list. The return type is provisional. */
Node2 *character_model_remove(Node2 *node)
{
    Node2 *previous = 0, *current;
    for (current = character_model_used_list; node != current; current = current->next)
        previous = current;
    if (current) {
        if (!previous)
            character_model_used_list = current->next;
        else
            previous->next = current->next;
    }
    current->next = character_model_free_list;
    character_model_free_list = current;
    --character_model_used_count;
    return current;
}
