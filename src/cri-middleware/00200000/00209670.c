/* Stream identifiers are known from the diagnostic; the payload type is provisional. */
typedef struct {
    int id;
    unsigned char reserved[24];
    void *stream;
} Record;

typedef struct {
    unsigned char reserved[56];
    Record records[16];
} Descriptor;

extern const char D_003c3278[], D_003c32e8[];
extern void lsc_report_error(const char *, ...);

void *lsc_get_entry_read_sectors(Descriptor *descriptor, int id)
{
    int index;
    if (descriptor == 0) {
        lsc_report_error(D_003c3278);
        return 0;
    }
    for (index = 0; index < 16; ++index) {
        if (descriptor->records[index].id == id)
            break;
    }
    if (index == 16) {
        lsc_report_error(D_003c32e8, id);
        return 0;
    }
    return descriptor->records[index].stream;
}
