/* Memory file descriptor fields and state names are provisional. */
typedef struct {
    unsigned char tag, state;
    unsigned short reserved;
    int unitSize, other, length, position, bytesRead, unitsRead;
    char name[20];
    int byteOffset, byteCount;
} Descriptor;

extern const char D_003c3588[], D_003c35a8[], D_003c35c8[];
extern void mfci_call_error_callback(Descriptor *, const char *);
extern void mfci_lock(void), mfci_unlock(void);
extern char *mfci_get_adr_size(const char *, int *);
extern void *memcpy(void *, const void *, unsigned int);
extern void *memset(void *, int, unsigned int);

int mfCiReqRd(Descriptor *descriptor, int units, char *output)
{
    int count, offset, bytes, size, copied;
    char *file;

    if (descriptor == 0) {
        mfci_call_error_callback(descriptor, D_003c3588);
        return 0;
    }
    if (units < 0) {
        mfci_call_error_callback(descriptor, D_003c35a8);
        return 0;
    }
    if (output == 0) {
        mfci_call_error_callback(descriptor, D_003c35c8);
        return 0;
    }
    if (units == 0) {
        descriptor->state = 1;
        return 0;
    }

    mfci_lock();
    descriptor->bytesRead = 0;
    count = descriptor->length - descriptor->position;
    if (units < count)
        count = units;
    offset = descriptor->position * descriptor->unitSize;
    bytes = count * descriptor->unitSize;
    descriptor->unitsRead = count;
    if (bytes == 0) {
        descriptor->state = 1;
        mfci_unlock();
        return 0;
    }
    descriptor->byteOffset = offset;
    descriptor->byteCount = bytes;
    descriptor->state = 2;
    file = mfci_get_adr_size(descriptor->name, &size);
    copied = size - descriptor->byteOffset < descriptor->byteCount
        ? size - descriptor->byteOffset : descriptor->byteCount;
    memcpy(output, file + descriptor->byteOffset, descriptor->byteCount);
    memset(output + copied, 0, descriptor->byteCount - copied);
    descriptor->bytesRead = descriptor->unitsRead * descriptor->unitSize;
    descriptor->position += descriptor->unitsRead;
    descriptor->state = 1;
    mfci_unlock();
    return descriptor->unitsRead;
}
