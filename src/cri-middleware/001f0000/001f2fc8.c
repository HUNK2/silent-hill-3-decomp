typedef struct {
    signed char active;
    unsigned char data[0x2f];
} Entry;

extern Entry D_0036b548[];
extern void cri_peak_meter_exec_handle(Entry *);

void cri_peak_meter_exec_server(void)
{
    Entry *entry = D_0036b548;
    int remaining = 7;
    do {
        if (entry->active == 1)
            cri_peak_meter_exec_handle(entry);
        ++entry;
    } while (--remaining >= 0);
}
