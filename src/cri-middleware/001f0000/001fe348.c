typedef struct {
    signed char state;
    unsigned char reserved[0xab];
} Entry;

extern Entry D_0036f0f0[16];
extern void ADXT_Destroy(Entry *);

void adxt_destroy_all(void)
{
    Entry *entry = D_0036f0f0;
    Entry *end = entry + 16;
    do {
        if (entry->state == 1)
            ADXT_Destroy(entry);
        ++entry;
    } while ((int)entry < (int)end);
}
