typedef struct {
    signed char active;
    unsigned char data[0x43];
} Entry;

extern Entry D_00378e90[];
extern void dtx_exec_object(Entry *);
extern void sj_lock(void);
extern void sj_unlock(void);

void dtx_exec_server(void)
{
    int remaining = 7;
    Entry *entry;
    sj_lock();
    entry = D_00378e90;
    do {
        if (entry->active == 1)
            dtx_exec_object(entry);
        ++entry;
    } while (--remaining >= 0);
    sj_unlock();
}
