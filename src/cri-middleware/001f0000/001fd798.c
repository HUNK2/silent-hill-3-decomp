typedef struct {
    signed char active;
    unsigned char data[0x47];
} Entry;

extern Entry D_00377688[];
extern void adxstm_exec_handle(Entry *);

void adxstm_exec_server(void)
{
    Entry *entry = D_00377688;
    int remaining = 39;
    do {
        if (entry->active == 1)
            adxstm_exec_handle(entry);
        ++entry;
    } while (--remaining >= 0);
}
