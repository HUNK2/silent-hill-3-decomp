/* Copy two payloads from the uncached view of a transfer record. */
typedef struct {
    int first_length;
    int second_length;
    unsigned char *first_destination;
    unsigned char *second_destination;
    unsigned char first[64];
    unsigned char second[1];
} Transfer;

void mc_read_end(unsigned address)
{
    const Transfer *record = (const Transfer *)(address | 0x20000000u);
    int i;
    if (record->first_length) {
        unsigned char *out = record->first_destination;
        for (i = 0; i < record->first_length; ++i)
            *out++ = record->first[i];
    }
    if (record->second_length) {
        unsigned char *out = record->second_destination;
        for (i = 0; i < record->second_length; ++i)
            *out++ = record->second[i];
    }
}
