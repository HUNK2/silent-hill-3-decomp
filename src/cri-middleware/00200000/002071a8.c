/* The descriptor holds a byte count, sector range and destination buffer. */
typedef struct {
    unsigned char reserved[8];
    unsigned long long byteCount;
    unsigned char other[12];
    int firstSector;
    unsigned char *buffer;
    int sectorCount;
} Descriptor;
extern void *memset(void *, int, unsigned int);

/* Clear the part of the last sector that lies past the end of the file. */
void htci_clear_read_tail(Descriptor *descriptor)
{
    unsigned long long size = descriptor->byteCount;
    unsigned long long end = ((unsigned long long)descriptor->firstSector + descriptor->sectorCount) * 2048;

    if (end > size) {
        int missing = end - size;

        memset(descriptor->buffer + descriptor->sectorCount * 2048 - missing, 0, missing);
    }
}
