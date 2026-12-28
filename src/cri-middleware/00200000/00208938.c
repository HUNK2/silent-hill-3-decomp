/* Image table offsets and file index fields are provisional. */
typedef struct {
    unsigned int sector;
    unsigned int size;
} Entry;

typedef struct {
    Entry *entries;
    int count;
    int nameOffset;
    int nameStrideMinusOne;
} ImageTable;

extern ImageTable D_0037a8f0;
extern int htci_compare_name(const char *, const char *);

void htci_find_cached_file(Entry *file, const char *path, Entry *entries, int count)
{
    Entry *entry;
    int index = 0;
    volatile Entry *emptyFile = file;
    if (count > 0) {
        entry = entries;
        do {
            int stride = D_0037a8f0.nameStrideMinusOne;
            int nameBase = D_0037a8f0.nameOffset * 8;
            int offset = stride * index + index;
            ++index;
            if (htci_compare_name(path, (const char *)entries + (nameBase + offset)) == 0) {
                file->sector = entry->sector;
                file->size = entry->size;
                return;
            }
            ++entry;
        } while (index < count);
    }
    emptyFile->size = 0;
    emptyFile->sector = 0;
}
