typedef struct {
    unsigned long long word;
    unsigned long long reserved;
} DmaTag;

extern void FlushCache(int);
extern int DIntr(void);
extern void EIntr(void);

void mpeg_start_dma_to_ipu(void *context, unsigned source, int remaining)
{
    unsigned chain = (((unsigned)context + 0x88fu) >> 4) << 4;
    DmaTag *tag = (DmaTag *)chain;
    int restore;

    if (remaining > 0) {
        do {
            int chunk = remaining < 0xfff41 ? remaining : 0xfff40;
            int kind;
            unsigned qwc;
            unsigned address = source & 0x0fffffffu;

            remaining -= chunk;
            kind = 0;
            if (remaining != 0)
                kind = 3;
            qwc = (chunk + 15) / 16;
            tag->word = ((unsigned long long)address << 32) | ((unsigned long long)kind << 28) | qwc;
            sh3_ee_sync_loads();
            source += chunk;
            ++tag;
        } while (remaining > 0);
    }
    FlushCache(0);
    restore = DIntr();
    *(volatile unsigned *)0x1000b430u = chain & 0x0fffffffu;
    *(volatile unsigned *)0x1000b420u = 0;
    *(volatile unsigned *)0x1000b400u = 0x105;
    if (restore)
        EIntr();
}
