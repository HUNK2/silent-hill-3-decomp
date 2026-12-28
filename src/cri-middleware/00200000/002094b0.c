/* Ring record and descriptor field names are provisional. */
typedef struct {
    int value;
    unsigned char reserved[28];
} Record;

typedef struct {
    unsigned char reserved[32];
    int start;
    int count;
    unsigned char other[16];
    Record records[16];
} Descriptor;

extern const char D_003c3278[], D_003c32c8[];
extern void lsc_report_error(const char *, ...);

int lsc_get_entry_id(Descriptor *descriptor, int index)
{
    int slot;
    Record *record;
    if (descriptor == 0) {
        lsc_report_error(D_003c3278);
        return -1;
    }
    if (index < 0 || index >= descriptor->count) {
        lsc_report_error(D_003c32c8, index);
        return -1;
    }
    slot = (descriptor->start + index) % 16;
    record = (Record *)((unsigned int)(slot * 32) + (unsigned int)descriptor + 56);
    return record->value;
}
