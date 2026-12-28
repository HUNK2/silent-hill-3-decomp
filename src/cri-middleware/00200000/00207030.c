/* Search the device's 13 records for a state-one entry that fails the probe. */
typedef struct {
    signed char state;
    unsigned char opaque[0x2f];
} Record;

extern Record D_0037a550[13];
extern int htci_is_handle_ready(Record *);
extern void htci_delay(void);

int htci_is_all_ready(void)
{
    int i = 0;
    Record *entry = D_0037a550;
    do {
        if (entry->state == 1 && htci_is_handle_ready(entry) == 0)
            return 0;
        ++i;
        htci_delay();
        ++entry;
    } while (i < 13);
    return 1;
}
