/* Diagnostics identify a filename and access mode. Entry layout is provisional. */
typedef struct {
    unsigned char reserved[28];
    char path[28];
} Entry;

extern Entry *mfci_alloc_handle(void);
extern void mfci_init_handle(Entry *);
extern void mfci_call_error_callback(const void *, const char *);
extern char *strcpy(char *, const char *);
extern const char D_003c34c8[], D_003c34f0[], D_003c3518[];

Entry *mfCiOpen(const char *path, int unused, int mode)
{
    Entry *entry;
    if (path == 0) {
        mfci_call_error_callback(path, D_003c34c8);
        return 0;
    }
    if (mode != 0) {
        mfci_call_error_callback(0, D_003c34f0);
        return 0;
    }
    entry = mfci_alloc_handle();
    if (entry == 0) {
        mfci_call_error_callback(0, D_003c3518);
        return 0;
    }
    strcpy(entry->path, path);
    mfci_init_handle(entry);
    return entry;
}
