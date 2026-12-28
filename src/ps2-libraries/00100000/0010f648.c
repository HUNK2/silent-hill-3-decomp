/* Walk active file slots and accumulate the operation's status bits. */
typedef struct {
    unsigned reserved[3];
    short flags;
    unsigned char data[0x4a];
} Slot;
typedef struct Block {
    struct Block *next;
    int count;
    Slot *entries;
} Block;
typedef struct { unsigned char data[0x1d8]; Block block; } Runtime;

int _fwalk(Runtime *runtime, int (*operate)(Slot *))
{
    int result = 0;
    Block *block = &runtime->block;
    while (block != 0) {
        int remaining = block->count;
        Slot *slot = block->entries;
        while (--remaining >= 0) {
            if (slot->flags != 0)
                result |= operate(slot);
            ++slot;
        }
        block = block->next;
    }
    return result;
}
