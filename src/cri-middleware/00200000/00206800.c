/* The file list stores 8-byte metadata records followed by fixed-width names. */
typedef struct {
    unsigned int sector, size;
} Record;
typedef struct {
    unsigned int sector, size;
    unsigned char reserved[32];
} FileInfo;
typedef struct {
    unsigned int reserved[2];
    unsigned int slots, nameBytes;
} Layout;

extern Layout D_0037a330;
extern char D_0037a458[];
extern int D_0037a348;
extern const char D_003c2be8[], D_003c2c00[], D_003c2c18[], D_003c2c30[];
extern void dvci_make_full_path(const char *, char *), srd_set_trace_code(int);
extern int sceCdSync(int), dvci_search_file(FileInfo *, const char *);
extern void debug_printf(const char *, ...);

int dvci_cache_file_list(Record *table, int count)
{
    int index = 0, found = 0, missing = 0;
    FileInfo file;
    if (count > 0) {
        do {
            unsigned int offset = D_0037a330.slots * sizeof(Record);
            const char *name = (const char *)table + (offset + (D_0037a330.nameBytes * index + index));
            if (*name != 0) {
                dvci_make_full_path(name, D_0037a458);
                srd_set_trace_code(0x1450);
                sceCdSync(0);
                srd_set_trace_code(0x1451);
                srd_set_trace_code(0x14b4);
                if (dvci_search_file(&file, D_0037a458) == 1) {
                    ++found;
                    srd_set_trace_code(0x14b5);
                    table[index].sector = file.sector;
                    table[index].size = file.size;
                    if (D_0037a348 == 0)
                        debug_printf(D_003c2be8, name);
                } else {
                    srd_set_trace_code(0x14b6);
                    if (D_0037a348 == 0)
                        debug_printf(D_003c2c00, name);
                    ++missing;
                }
            }
        } while (++index < count);
    }
    if (D_0037a348 == 0)
        debug_printf(D_003c2c18, found);
    if (missing > 0 && D_0037a348 != 2)
        debug_printf(D_003c2c30, 10);
    return found;
}

