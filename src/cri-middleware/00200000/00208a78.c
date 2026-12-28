/* File-list entry and cache configuration fields are provisional. */
enum { RecordBytes = 137 };
extern void *D_0037a8f0;
extern int D_0037a904;
extern unsigned char D_01f1f580[4096];
extern const char D_003c3198[], D_003c31c0[];
extern void *memset(void *, int, unsigned int);
extern void htci_clear_file_list(void), htci_wait_disc_read(void), htci_close_file_list(void);
extern int htci_read_list_file(const char *, void *);
extern int htci_parse_file_list(void *, const void *, int, int), htci_cache_file_list(void *, int);
extern void debug_printf(const char *, ...), htci_call_error_callback(const void *, const char *);

int htci_load_dir_info_name_size(const char *path, void *output, int outputBytes, unsigned int nameBytes)
{

    int count;
    unsigned int width;
    memset(D_01f1f580, 0, sizeof(D_01f1f580));
    if (D_0037a8f0 == 0)
        htci_clear_file_list();
    htci_wait_disc_read();
    htci_close_file_list();
    if (path == 0 || output == 0 || outputBytes == 0)
        return 0;
    if (!htci_read_list_file(path, D_01f1f580)) {
        if (D_0037a904 != 2)
            debug_printf(D_003c3198, path);
        htci_call_error_callback(0, D_003c31c0);
        return 0;
    }
    width = nameBytes + 9;
    count = htci_parse_file_list(output, D_01f1f580, outputBytes / width, nameBytes++);
    return (outputBytes / width) * 8 + htci_cache_file_list(output, count) * nameBytes;
}





