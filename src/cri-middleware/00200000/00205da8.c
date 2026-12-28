/* Seek origin values and descriptor fields are inferred from the updates. */
typedef struct {
    int reserved[2];
    int length;
    int position;
    int unknown;
    int pending;
} Descriptor;

extern const char D_003c2b48[];
extern void dvci_call_error_callback(Descriptor *, const char *);

int dvci_seek(Descriptor *descriptor, int offset, int origin)
{
    int position;
    if (descriptor == 0) {
        dvci_call_error_callback(descriptor, D_003c2b48);
        return 0;
    }

    if (origin == 0)
        descriptor->position = offset;
    else if (origin == 2)
        descriptor->position = descriptor->length + offset;
    else if (origin == 1)
        descriptor->position += offset;

    descriptor->pending = 0;
    position = descriptor->position;
    if (position >= descriptor->length)
        position = descriptor->length;
    if (position < 0)
        position = 0;
    return descriptor->position = position;
}
