/* Each record begins with its in-use flag. */
typedef struct {
    signed char active;
    unsigned char reserved[71];
} Record;

extern Record D_003796c0[40];

/* Return the last unused record, or null when all are in use. */
Record *dvci_alloc_handle(void)
{
    Record *available = 0;
    int i;

    for (i = 0; i < 40; i++) {
        if (D_003796c0[i].active == 0)
            available = &D_003796c0[i];
    }
    return available;
}
