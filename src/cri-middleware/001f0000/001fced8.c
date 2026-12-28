typedef struct {
    signed char active;
    char reserved[71];
} Entry;

extern volatile int D_00377678;
extern int D_0037767c;
extern Entry D_00377688[];
extern void adxstm_init_handle(Entry *, int, int, int, int);

Entry *adxstm_alloc_handle(int first, int second, int size, int fourth)
{
    Entry *entry = 0;
    int i;

    for (i = 0; i < D_0037767c; ++i) {
        entry = &D_00377688[D_00377678 + i];
        if (!entry->active)
            break;
    }
    if (i == D_0037767c)
        return 0;
    adxstm_init_handle(entry, first, second, size, fourth);
    return entry;
}
