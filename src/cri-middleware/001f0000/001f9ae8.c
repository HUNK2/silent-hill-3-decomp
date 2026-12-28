typedef struct Bank Bank;
struct Bank {
    Bank *next;
    int reserved0, count;
    unsigned short entryCount;
    char reserved1[2];
    char name[256];
    char reserved2[8];
};

typedef struct {
    unsigned short index, length;
    int offset;
} Entry;

extern Bank *D_0036ca20[256];
extern int adxf_check_partition_file_id(unsigned, int);
extern char *strncpy(char *, const char *, unsigned);

int adxf_get_afs_file_range(unsigned bankIndex, int index, char *name,
    int *offset, int *length)
{
    int status = adxf_check_partition_file_id(bankIndex, index);
    Bank *bank;
    const Entry *entry;
    const unsigned short *lengths;
    int bytes, i;

    if (status < 0) {
        *offset = -1;
        *length = -1;
        return status;
    }

    goto lookup;
found:
    strncpy(name, bank->name, 256);
    *offset = entry->offset;
    *length = entry->length;
    return status;
lookup:
    bank = D_0036ca20[bankIndex];
    while (bank->next) {
        const Entry *entries = (const Entry *)(bank + 1);
        for (i = 0; i < bank->entryCount; ++i) {
            entry = &entries[i];
            if (entry->index == index)
                goto found;
        }
        bank = bank->next;
    }

    lengths = (const unsigned short *)(bank + 1);
    bytes = *lengths++;
    for (i = 0; i < index; ++i)
        bytes += lengths[i];
    strncpy(name, bank->name, 256);
    *offset = bytes;
    *length = lengths[index];
    return status;
}
