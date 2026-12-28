typedef struct {
    signed char active;
    char reserved[0x47];
} Entry;

extern volatile int D_00377670;
extern int D_00377674;
extern Entry D_00377688[];
extern void adxstm_init_handle(Entry *, void *, void *, int, int);

Entry *adxstm_alloc_rt_handle(void *file, void *buffer, int size, int flags)
{
    Entry *entry = 0;
    int index;

    for (index = 0; index < D_00377674; ++index) {
        entry = &D_00377688[D_00377670 + index];
        if (entry->active == 0)
            break;
    }
    if (index == D_00377674)
        return 0;
    adxstm_init_handle(entry, file, buffer, size, flags);
    return entry;
}
