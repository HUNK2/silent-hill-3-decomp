/* File descriptor layout beyond its size field is provisional. */
typedef struct {
    unsigned int sector;
    volatile unsigned int size;
    unsigned char reserved[40];
} CdFile;

extern char D_0037a200[];
extern int D_0037a348;
extern const char D_003c29e8[], D_003c2a18[], D_003c2a40[];
extern void dvci_call_error_callback(void *, const char *);
extern int dvci_lookup_file(const char *, CdFile *);
extern void dvci_make_full_path(const char *, char *);
extern void srd_set_trace_code(int);
extern int sceCdSync(int);
extern int dvci_search_file(CdFile *, const char *);
extern void debug_printf(const char *, ...);

unsigned int dvCiGetFileSize(const char *path)
{
    CdFile file;
    unsigned int size;
    if (path == 0) {
        dvci_call_error_callback(0, D_003c29e8);
        return 0;
    }
    dvci_lookup_file(path, &file);
    size = file.size;
    if (size == 0) {
        dvci_make_full_path(path, D_0037a200);
        srd_set_trace_code(0x1194);
        sceCdSync(0);
        srd_set_trace_code(0x1195);
        if (!dvci_search_file(&file, D_0037a200)) {
            if (D_0037a348 != 2)
                debug_printf(D_003c2a18, D_0037a200);
            dvci_call_error_callback(0, D_003c2a40);
            return 0;
        }
        return file.size;
    }
    return size;
}
