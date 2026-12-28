/* Stream identifiers are known from the diagnostic; the field names are provisional. */
typedef struct {
    int id;
    unsigned char reserved[20];
    int value;
    unsigned char padding[4];
} Record;

typedef struct {
    unsigned char reserved[56];
    Record records[16];
} Descriptor;

extern const char D_003c3278[], D_003c32e8[];
extern void lsc_report_error(const char *, ...);

int lsc_get_entry_stat(Descriptor *descriptor, int id)
{
    int index;
    if (descriptor == 0) {
        lsc_report_error(D_003c3278);
        return -1;
    }
    for (index = 0; index < 16; ++index) {
        if (descriptor->records[index].id == id)
            break;
    }
    if (index == 16) {
        lsc_report_error(D_003c32e8, id);
        return -1;
    }
    return descriptor->records[index].value;
}
