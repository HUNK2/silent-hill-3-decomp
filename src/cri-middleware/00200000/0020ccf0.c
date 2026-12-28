typedef struct Node {
    struct Node *next;
    int reserved;
    float key;
    int value;
} Node;

typedef struct {
    int fields[3];
    Node *pool;
    int capacity;
    Node *head;
    int counters[4];
} State;

/* Link the pool into a free list and clear the four counters. */
void sj_uni_reset(State *state)
{
    int i;
    Node *node = state->pool;

    state->head = node;
    for (i = 0; i < state->capacity - 1; i++) {
        node[i].next = &node[i + 1];
        node[i].key = 0;
        node[i].value = 0;
    }
    node[i].next = 0;
    node[i].key = 0;
    node[i].value = 0;
    for (i = 3; i >= 0; --i)
        state->counters[i] = 0;
}
