typedef struct {
    unsigned char reserved[0x7c];
    int key;
} Node;
typedef struct {
    unsigned char reserved0[0xc];
    Node *nodes;
    unsigned char reserved1[0x320];
} Slot;
extern Slot D_003cff40[];
extern int D_0034d0d8[2];

int pad_has_buffer_changed(int slot)
{
    Node *nodes[2];
    nodes[0] = D_003cff40[slot].nodes;
    nodes[1] = nodes[0] + 1;
    if (nodes[0]->key == 0)
        return 0;
    if (D_0034d0d8[0] == nodes[0]->key &&
        D_0034d0d8[1] == nodes[1]->key)
        return 0;
    D_0034d0d8[0] = nodes[0]->key;
    D_0034d0d8[1] = nodes[1]->key;
    return 1;
}
