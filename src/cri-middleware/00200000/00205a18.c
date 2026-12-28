/* The file layout beyond its size field is provisional. */
typedef struct {
    unsigned int sector;
    unsigned int size;
    unsigned char reserved[40];
} CdFile;

extern char D_0037a200[];
extern int dvci_lookup_file(const char *, CdFile *);
extern void dvci_make_full_path(const char *, char *);
extern void srd_set_trace_code(int);
extern int sceCdSync(int), dvci_search_file(CdFile *, const char *);

int dvci_is_exist_file(const char *path)
{
    CdFile file;
    if (path == 0)
        return 0;
    dvci_lookup_file(path, &file);
    if (file.size == 0) {
        dvci_make_full_path(path, D_0037a200);
        srd_set_trace_code(0x1130);
        sceCdSync(0);
        srd_set_trace_code(0x1131);
        if (!dvci_search_file(&file, D_0037a200))
            return 0;
    }
    return 1;
}
