/* Descriptor names describe only the observed conversions between block sizes. */
typedef struct {
    int tag;
    int blockSize;
    int length;
    int blockCount;
    int blockIndex;
    int byteOffset;
    int offsetBlocks;
} Descriptor;

extern const char D_003c3620[];
extern void mfci_call_error_callback(Descriptor *, const char *);

void mfci_set_sector_len(Descriptor *descriptor, int size)
{
    int previousSize, length, index;
    if (descriptor == 0) {
        mfci_call_error_callback(descriptor, D_003c3620);
        return;
    }

    length = descriptor->length;
    index = descriptor->blockIndex;
    previousSize = descriptor->blockSize;
    descriptor->blockSize = size;
    descriptor->blockCount = (length + size - 1) / size;
    descriptor->blockIndex = index * previousSize / size;
    descriptor->byteOffset = descriptor->offsetBlocks * size;
}
