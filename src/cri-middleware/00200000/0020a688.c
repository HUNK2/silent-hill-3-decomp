/* Diagnostic strings identify the entry number and access mode. */
typedef struct Entry Entry;
extern Entry *mfci_alloc_handle(void);
extern void mfci_init_handle(Entry *);
extern void mfci_call_error_callback(Entry *, const char *);
extern const char D_003c3638[], D_003c3668[], D_003c3690[];

Entry *mfCiOpenEntry(int number, int unused, int mode)
{
    Entry *entry;
    if (number <= 0) {
        mfci_call_error_callback(0, D_003c3638);
        return 0;
    }
    if (mode != 0) {
        mfci_call_error_callback(0, D_003c3668);
        return 0;
    }
    entry = mfci_alloc_handle();
    if (entry == 0) {
        mfci_call_error_callback(0, D_003c3690);
        return 0;
    }
    mfci_init_handle(entry);
    return entry;
}
