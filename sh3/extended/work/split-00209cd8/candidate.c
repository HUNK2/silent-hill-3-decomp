/* Queue records and completion callback parameters are provisional. */
typedef struct {
    unsigned int reserved;
    unsigned int nameAddress;
    unsigned int other;
    int mode, start, sectors;
    unsigned char tail[8];
} Record;
typedef struct {
    unsigned char tag, state, status;
    signed char callbackMode;
    unsigned char reserved[28];
    int readIndex, count;
    void *request;
    unsigned char other[12];
    Record records[16];
} Descriptor;

extern void FUN_001fd298(void *);
extern void FUN_002097e0(void);
extern void FUN_002090d0(Descriptor *, char *, int, int, int);

void FUN_00209cd8(Descriptor *descriptor)
{
    unsigned int nameAddress = 0;
    int mode = 0, start = 0, sectors = 0;
    int index, ready;
    Record *record;
    if (descriptor->request == 0)
        return;

    ready = 1;
    FUN_001fd298(descriptor->request);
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
        FUN_002097e0();
        descriptor->state = ready;
    }
    if (descriptor->callbackMode == ready)
        return FUN_002090d0(descriptor, (char *)nameAddress, mode, start, sectors);
}














