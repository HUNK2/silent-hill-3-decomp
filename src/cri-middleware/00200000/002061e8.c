/* File descriptor layout beyond its size field is provisional. */
typedef struct {
    unsigned int sector;
    volatile unsigned int size;
    unsigned char reserved[40];
} CdFile;

extern char D_0037a200[];
extern int D_0037a348;
extern const char D_003c2a18[];
extern int dvci_lookup_file(const char *, CdFile *);
extern void dvci_make_full_path(const char *, char *);
extern void srd_set_trace_code(int);
extern int sceCdSync(int);
extern int dvci_search_file(CdFile *, const char *);
extern void debug_printf(const char *, ...);

unsigned int dvci_find_file_size(const char *path)
{
    CdFile file;
    unsigned int size;
    dvci_lookup_file(path, &file);
    size = file.size;
    if (size == 0) {
        dvci_make_full_path(path, D_0037a200);
        srd_set_trace_code(0x125c);
        sceCdSync(0);
        srd_set_trace_code(0x125d);
        if (!dvci_search_file(&file, D_0037a200)) {
            if (D_0037a348 != 2)
                debug_printf(D_003c2a18, D_0037a200);
            return 0;
        }
        return file.size;
    }
    return size;
}
