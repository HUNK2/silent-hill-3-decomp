/* Reserve the first free 64-byte slot while interrupts are disabled. */
typedef struct Slot {
    unsigned char prefix[0x10];
    volatile unsigned flags;
    struct Slot *next;
    unsigned mark;
    unsigned char trailing[0x24];
} Slot;
typedef struct { int active; Slot *slots; int count; } SlotTable;
extern int DIntr(void), EIntr(void);

Slot *sif_rpc_alloc_packet(SlotTable *table)
{
    Slot *slot;
    int count, index;
    DIntr();
    count = table->count;
    slot = table->slots;
    for (index = 0; index < count; ++index, ++slot) {
        if (!(slot->flags & 1)) {
            int sequence, mark;
            slot->flags = ((unsigned)index << 16) | 5;
            sequence = ++table->active;
            if (sequence == 1) {
                ++table->active;
                mark = 1;
            } else {
                mark = sequence;
            }
            slot->next = slot;
            slot->mark = mark;
            EIntr();
            return slot;
        }
    }
    EIntr();
    return 0;
}
