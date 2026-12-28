
typedef struct {
    unsigned char data[0x7c];
    int count;
} Block;

typedef struct {
    unsigned char unknown[0xc];
    Block *blocks;
    unsigned char reserved[0x320];
} Entry;

extern Entry D_003cff40[];
extern void SyncDCache(void *, void *);

Block *pad_get_latest_buffer(int index)
{
    Block *blocks[2];
    blocks[0] = D_003cff40[index].blocks;
    blocks[1] = blocks[0] + 1;
    SyncDCache(blocks[0], blocks[0] + 2);
    return blocks[blocks[0]->count < blocks[1]->count];
}
