typedef struct Resource_0 Resource_0;
typedef struct {
    unsigned char reserved[24];
    int status;
    int position;
} Record_0;
typedef struct {
    signed char tag, state;
    unsigned char reserved[30];
    int index;
    int count;
    Resource_0 *file;
    int position;
    unsigned char other[8];
    Record_0 records[16];
} Descriptor_0;

extern const char D_003c33f8[];
extern void lsc_report_error(const char *, ...);
extern int adxstm_get_status(Resource_0 *);
extern int adxstm_tell(Resource_0 *);

/* SH3_CONTEXT 0x00209c28 */
void lsc_exec_read_entry(Descriptor_0 *descriptor)
{
    Resource_0 *file = descriptor->file;
    Record_0 *record;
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

typedef struct {
    unsigned int reserved;
    unsigned int nameAddress;
    unsigned int other;
    int mode, start, sectors;
    unsigned char tail[8];
} Record_1;
typedef struct {
    unsigned char tag, state, status;
    signed char callbackMode;
    unsigned char reserved[28];
    int readIndex, count;
    void *request;
    unsigned char other[12];
    Record_1 records[16];
} Descriptor_1;

extern void adxstm_close(void *);
extern void lsc_call_queue_end_callback(void);
extern void FUN_002090d0(Descriptor_1 *, char *, int, int, int);

/* SH3_CONTEXT 0x00209cd8 */
void lsc_exec_end_entry(Descriptor_1 *descriptor)
{
    unsigned int nameAddress = 0;
    int mode = 0, start = 0, sectors = 0;
    int index, ready;
    Record_1 *record;
    if (descriptor->request == 0)
        return;

    ready = 1;
    adxstm_close(descriptor->request);
    descriptor->request = 0;
    if (descriptor->callbackMode == ready) {
        index = descriptor->readIndex;
        record = &descriptor->records[index];
        start = record->start;
        nameAddress = record->nameAddress;
        mode = record->mode;
        sectors = record->sectors;
    } else {
        index = descriptor->readIndex;
    }
    descriptor->count--;
    descriptor->readIndex = (index + 1) % 16;
    if (descriptor->count <= 0) {
        lsc_call_queue_end_callback();
        descriptor->state = ready;
    }
    if (descriptor->callbackMode == ready)
        return FUN_002090d0(descriptor, (char *)nameAddress, mode, start, sectors);
}

typedef struct {
    unsigned char reserved[24];
    int state, progress;
} Record_2;
typedef struct {
    signed char tag, state;
    unsigned char reserved02[2];
    signed char blocked;
    unsigned char reserved05[27];
    int start, count;
    void *stream;
    int sectors;
    unsigned char reserved30[8];
    Record_2 records[16];
} Descriptor_2;

extern void lsc_exec_wait_entry(Descriptor_2 *);

void lsc_exec_object(Descriptor_2 *descriptor)
{
    if (descriptor->blocked == 1)
        return;
    if (descriptor->state != 2)
        return;
    if (descriptor->count <= 0)
        return;
    if (descriptor->records[descriptor->start].state == 1)
        lsc_exec_read_entry(descriptor);
    if (descriptor->records[descriptor->start].state == 2)
        lsc_exec_end_entry(descriptor);
    if (descriptor->records[descriptor->start].state != 0)
        return;
    lsc_exec_wait_entry(descriptor);
}
