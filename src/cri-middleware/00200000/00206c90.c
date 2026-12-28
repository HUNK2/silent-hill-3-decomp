/* File-list entry and cache configuration fields are provisional. */
enum { RecordBytes = 137 };
extern void *D_0037a330;
extern int D_0037a348;
extern unsigned char D_01f1e580[4096];
extern const char D_003c2c90[], D_003c2cb8[];
extern void *memset(void *, int, unsigned int);
extern void dvci_clear_file_list(void);
extern int dvci_read_file_list(const char *, void *);
extern int dvci_parse_file_list(void *, const void *, int, int), dvci_cache_file_list(void *, int);
extern void debug_printf(const char *, ...), dvci_call_error_callback(const void *, const char *);

int dvci_load_dir_info(const char *path, void *output, int outputBytes)
{
    int count, width;
    memset(D_01f1e580, 0, sizeof(D_01f1e580));
    if (D_0037a330 == 0)
        dvci_clear_file_list();
    if (path == 0 || output == 0 || outputBytes == 0) {
        dvci_clear_file_list();
        return 0;
    }
    if (!dvci_read_file_list(path, D_01f1e580)) {
        if (D_0037a348 != 2)
            debug_printf(D_003c2c90, path);
        dvci_call_error_callback(0, D_003c2cb8);
        return 0;
    }
    width = RecordBytes;
    count = dvci_parse_file_list(output, D_01f1e580, outputBytes / width, 129);
    return dvci_cache_file_list(output, count) * RecordBytes;
}
