typedef struct {
    signed char active;
    unsigned char data[0x37];
} Entry;

extern Entry D_0036c6a0[];
extern void adxf_close(Entry *);

void adxf_close_all(void)
{
    Entry *entry = D_0036c6a0;
    int remaining = 15;
    do {
        if (entry->active == 1)
            adxf_close(entry);
        ++entry;
    } while (--remaining >= 0);
}
