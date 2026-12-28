/* File cache and descriptor fields are provisional. */
typedef struct {
    unsigned int sector, size;
    unsigned char reserved[32];
} FileInfo;

typedef struct {
    signed char active, cached, state, tag;
    unsigned int size, sectors, position, offset, pending, error;
    void *request;
    FileInfo file;
} Descriptor;

extern char D_0037a200[];
extern int D_0037a348;
extern const char D_003c2a70[], D_003c2a98[], D_003c2ac0[], D_003c2af0[], D_003c2b18[];
extern Descriptor *dvci_alloc_handle(void);
extern void dvci_clear_handle(Descriptor *);
extern int dvci_lookup_file(const char *, FileInfo *), dvci_search_file(FileInfo *, const char *);
extern void dvci_make_full_path(const char *, char *), srd_set_trace_code(int);
extern int sceCdSync(int);
extern void dvci_call_error_callback(const void *, const char *), debug_printf(const char *, ...);

Descriptor *dvCiOpen(const char *path, int unused, int mode)
{
    Descriptor *descriptor;
    FileInfo *file;
    unsigned int size;
    int special;
    if (path == 0) {
        dvci_call_error_callback(path, D_003c2a70);
        return 0;
    }
    if (mode != 0) {
        dvci_call_error_callback(0, D_003c2a98);
        return 0;
    }
    descriptor = dvci_alloc_handle();
    if (descriptor == 0) {
        dvci_call_error_callback(0, D_003c2ac0);
        return 0;
    }

    file = &descriptor->file;
    special = dvci_lookup_file(path, file);
    size = descriptor->file.size;
    if (size == 0) {
        dvci_make_full_path(path, D_0037a200);
        if (D_0037a348 != 2)
            debug_printf(D_003c2af0, D_0037a200);
        srd_set_trace_code(0x11f8);
        sceCdSync(0);
        srd_set_trace_code(0x11f9);
        if (!dvci_search_file(file, D_0037a200)) {
            dvci_call_error_callback(0, D_003c2b18);
            dvci_clear_handle(descriptor);
            return 0;
        }
        descriptor->cached = 0;
        size = descriptor->file.size;
    } else {
        descriptor->cached = 1;
    }
    descriptor->sectors = (size + 2047u) >> 11;
    descriptor->active = 1;
    descriptor->size = size;
    descriptor->position = 0;
    descriptor->error = 0;
    descriptor->offset = 0;
    descriptor->pending = 0;
    descriptor->state = 0;
    descriptor->request = 0;
    if (special == 1)
        descriptor->sectors = 0x7fffffff;
    return descriptor;
}
