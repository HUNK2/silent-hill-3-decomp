/* Optical-file fields and image table types are provisional. */
typedef struct {
    unsigned int sector;
    unsigned int size;
    unsigned char reserved[40];
} CdFile;
typedef struct {
    void *entries;
    int count;
} ImageTable;

extern const char D_003c2c60[], D_003c2c68[];
extern int D_0037a348;
extern volatile ImageTable D_0037a330;
extern int strcmp(const char *, const char *);
extern void debug_printf(const char *, ...);
extern void dvci_find_cached_file(CdFile *, const char *, void *, int);

int dvci_lookup_file(const char *path, CdFile *file)
{
    void *entries;
    volatile CdFile *emptyFile = file;
    if (strcmp(D_003c2c60, path) == 0) {
        file->sector = 0;
        file->size = (unsigned int)-1;
        if (D_0037a348 != 2)
            debug_printf(D_003c2c68, '.');
        return 1;
    }

    emptyFile->sector = 0;
    emptyFile->size = 0;
    entries = D_0037a330.entries;
    if (entries != 0)
        dvci_find_cached_file(file, path, entries, D_0037a330.count);
    return 0;
}
