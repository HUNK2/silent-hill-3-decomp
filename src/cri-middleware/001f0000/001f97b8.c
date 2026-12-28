typedef struct {
    signed char active;
    unsigned char data[0x37];
} Entry;

extern Entry D_0036c6a0[];
extern void adxf_update_handle(Entry *);
extern void cri_lock_enter(void);
extern void cri_lock_leave(void);

void adxf_update_all_handles(void)
{
    int remaining = 15;
    Entry *entry;
    cri_lock_enter();
    entry = D_0036c6a0;
    do {
        if (entry->active == 1)
            adxf_update_handle(entry);
        ++entry;
    } while (--remaining >= 0);
    cri_lock_leave();
}
