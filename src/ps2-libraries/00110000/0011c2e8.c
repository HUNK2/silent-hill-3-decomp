typedef struct {
    unsigned scratch_address;
    unsigned reserved;
    unsigned first[4], second[4];
    unsigned char unused[0x104];
    int count;
    unsigned char tail[0x10];
} Bank;

typedef struct {
    unsigned char reserved[0x590];
    Bank bank[2];
    int selected;
} State;

typedef struct {
    unsigned long long word;
    unsigned long long reserved;
} Tag;

extern Tag D_003cfd40[];
extern int DIntr(void);
extern void EIntr(void);

void mpeg_start_reference_to_spr_dma(State *state)
{
    Tag *tag = (Tag *)(((unsigned)D_003cfd40 & 0x0fffffffu) | 0x20000000u);
    int selected = state->selected;
    int count = state->bank[selected].count;
    int i;
    int restore;

    i = 0;
    if (count > 0) {
        do {
            int next;
            unsigned second;

            tag[0].word = ((unsigned long long)(state->bank[selected].first[i] & 0x0fffffffu) << 32)
                | 0x30000030u;
            second = state->bank[selected].second[i];
            /* DMA tag id: ref (3) while more follow, refe (0) for the last. */
            next = i == count - 1 ? 0 : 3;
            tag[1].word = ((unsigned long long)(second & 0x0fffffffu) << 32)
                | ((unsigned long long)next << 28) | 0x30u;
            tag += 2;
            ++i;
        } while (i < count);
    }
    restore = DIntr();
    sh3_ee_sync_loads();
    *(volatile unsigned *)0x1000d480u = state->bank[state->selected].scratch_address;
    *(volatile unsigned *)0x1000d430u = (unsigned)D_003cfd40;
    *(volatile unsigned *)0x1000d420u = 0;
    *(volatile unsigned *)0x1000d400u = 0x105;
    if (restore)
        EIntr();
}
