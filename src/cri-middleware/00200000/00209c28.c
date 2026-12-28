/* Descriptor fields and status meanings are provisional. */
typedef struct Resource Resource;
typedef struct {
    unsigned char reserved[24];
    int status;
    int position;
} Record;
typedef struct {
    signed char tag, state;
    unsigned char reserved[30];
    int index;
    int count;
    Resource *file;
    int position;
    unsigned char other[8];
    Record records[16];
} Descriptor;

extern const char D_003c33f8[];
extern void lsc_report_error(const char *, ...);
extern int adxstm_get_status(Resource *), adxstm_tell(Resource *);

void lsc_exec_read_entry(Descriptor *descriptor)
{
    Resource *file = descriptor->file;
    Record *record;
    int status;
    if (file == 0) {
        lsc_report_error(D_003c33f8);
        return;
    }

    record = &descriptor->records[descriptor->index];
    status = adxstm_get_status(file);
    if (status == 4)
        descriptor->state = 3;
    else if (status == 2)
        record->position = adxstm_tell(descriptor->file);
    else if (status == 3) {
        int position = descriptor->position;
        record->status = 2;
        record->position = position;
    }
}
