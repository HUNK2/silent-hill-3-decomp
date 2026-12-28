/* List and callback fields are inferred from their access widths. */
typedef struct Node {
    struct Node *next;
    int reserved[2];
    int value;
} Node;

typedef struct {
    int reserved[6];
    Node *heads[4];
    void (*onError)(int, int);
    int context;
} Lists;

int sj_uni_get_num_data(Lists *lists, unsigned int index)
{
    int sum;
    Node *node;
    if (index >= 4) {
        if (!lists->onError)
            goto invalid;
        lists->onError(lists->context, -3);
invalid:
        return 0;
    }
    node = lists->heads[index];
    sum = 0;
    if (node) {
        do {
            Node *next = node->next;
            sum += node->value;
            node = next;
        } while (node);
    }
    return sum;
}
