/* Seek origin values and descriptor fields are inferred. */
typedef struct {
    int reserved[3];
    int length;
    int position;
} Descriptor;

extern const char D_003c3548[];
extern void mfci_call_error_callback(Descriptor *, const char *);
extern void mfci_lock(void), mfci_unlock(void);

int mfci_seek(Descriptor *descriptor, int offset, int origin)
{
    int position;
    if (descriptor == 0) {
        mfci_call_error_callback(descriptor, D_003c3548);
        return 0;
    }
    mfci_lock();
    if (origin == 0)
        descriptor->position = offset;
    else if (origin == 2)
        descriptor->position = descriptor->length + offset;
    else if (origin == 1)
        descriptor->position += offset;

    position = descriptor->position;
    if (position >= descriptor->length)
        position = descriptor->length;
    if (position < 0)
        position = 0;
    descriptor->position = position;
    mfci_unlock();
    return descriptor->position;
}
