/* The allocator returns a free 56-byte entry, or null if the table is full. */
typedef struct {
    unsigned char active, ready, flag2, flag3;
    int field4, field8, reserved[3], offsets[3], other[2], size;
    unsigned char tail[8];
} Entry;
extern Entry *adxf_find_free_handle(void);

Entry *adxf_alloc_handle(void)
{
    volatile Entry *entry = adxf_find_free_handle();
    if (entry != 0) {
        entry->active = 1;
        entry->size = 0x200;
        entry->ready = 1;
        entry->field4 = 0;
        entry->offsets[0] = 0;
        entry->offsets[1] = 0;
        entry->offsets[2] = 0;
        entry->flag2 = 0;
        entry->field8 = 0;
        entry->flag3 = 0;
    }
    return (Entry *)entry;
}
