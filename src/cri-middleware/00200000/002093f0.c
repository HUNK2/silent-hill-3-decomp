typedef struct {
    signed char active;
    unsigned char data[0x237];
} Entry;

extern Entry D_0037ab70[];
extern void lsc_exec_object(Entry *);

void lsc_exec_server(void)
{
    Entry *entry = D_0037ab70;
    int remaining = 15;
    do {
        if (entry->active == 1)
            lsc_exec_object(entry);
        ++entry;
    } while (--remaining >= 0);
}
