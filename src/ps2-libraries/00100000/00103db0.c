typedef struct Queue Queue;
typedef struct Node {
    unsigned first, second, third, reserved, fourth, fifth;
    unsigned padding[8];
    struct Node *next;
    unsigned state;
    Queue *queue;
} Node;

struct Queue {
    unsigned reserved[2];
    Node *head;
};

extern void DIntr(void), EIntr(void);

void sceSifRegisterRpc(Node *node, unsigned first, unsigned second, unsigned third,
                 unsigned fourth, unsigned fifth, Queue *queue)
{
    Node *head;
    DIntr();
    *(volatile unsigned *)&node->state = 0;
    *(Node *volatile *)&node->next = 0;
    node->first = first;
    head = queue->head;
    node->second = second;
    node->third = third;
    node->fourth = fourth;
    node->fifth = fifth;
    node->queue = queue;
    if (!head)
        queue->head = node;
    else {
        Node *tail = head;
        while (tail->next)
            tail = tail->next;
        tail->next = node;
    }
    EIntr();
}

