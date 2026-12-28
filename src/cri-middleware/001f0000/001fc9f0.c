typedef struct {
    signed char active;
    unsigned char data[0x9b];
} Entry;

extern Entry D_00376cb0[];
extern void adxsjd_exec_handle(Entry *);

void adxsjd_exec_server(void)
{
    Entry *entry = D_00376cb0;
    int remaining = 15;
    do {
        if (entry->active == 1)
            adxsjd_exec_handle(entry);
        ++entry;
    } while (--remaining >= 0);
}
