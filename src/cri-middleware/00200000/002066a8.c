/* File information and CD read option fields are provisional. */
typedef struct {
    unsigned int sector, size;
    unsigned char reserved[32];
} CdFile;
typedef struct { char chars[5]; } Prefix;
typedef struct { unsigned char retries, speed, pattern, reserved; } ReadMode;

extern const char D_003c2be0[];
extern char D_0037a458[128];
extern void *memset(void *, int, unsigned int);
extern int strcasecmp(const char *, const char *);
extern int htci_read_list_file(const char *, void *);
extern void dvci_make_full_path(const char *, char *), srd_set_trace_code(int);
extern int sceCdSync(int), dvci_search_file(CdFile *, const char *);
extern int sceCdRead(unsigned int, int, void *, const ReadMode *);

int dvci_read_file_list(const char *path, void *output)
{
    CdFile file;
    ReadMode mode;
    Prefix prefix;

    prefix = *(const Prefix *)path;
    prefix.chars[4] = 0;
    if (strcasecmp(prefix.chars, D_003c2be0) == 0)
        return htci_read_list_file(path + 4, output);

    memset(D_0037a458, 0, sizeof(D_0037a458));
    dvci_make_full_path(path, D_0037a458);
    srd_set_trace_code(0x12c0);
    sceCdSync(0);
    srd_set_trace_code(0x12c1);
    srd_set_trace_code(0x1324);
    if (!dvci_search_file(&file, D_0037a458)) {
        srd_set_trace_code(0x1325);
        return 0;
    }

    srd_set_trace_code(0x1326);
    mode.speed = 1;
    mode.retries = 0;
    mode.pattern = 0;
    mode.reserved = 0;
    srd_set_trace_code(0x1388);
    if (!sceCdRead(file.sector, 2, output, &mode)) {
        srd_set_trace_code(0x1389);
        return 0;
    }
    srd_set_trace_code(0x138a);
    srd_set_trace_code(0x13ec);
    sceCdSync(0);
    srd_set_trace_code(0x13ed);
    return 1;
}
