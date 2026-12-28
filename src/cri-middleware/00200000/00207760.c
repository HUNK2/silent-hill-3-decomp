/* Each record begins with its in-use flag. */
typedef struct {
    signed char active;
    unsigned char reserved[47];
} Record;

extern Record D_0037a550[13];

/* Return the last unused record, or null when all are in use. */
Record *htci_alloc_handle(void)
{
    Record *available = 0;
    int i;

    for (i = 0; i < 13; i++) {
        if (D_0037a550[i].active == 0)
            available = &D_0037a550[i];
    }
    return available;
}
