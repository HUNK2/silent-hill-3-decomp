/* Registration wrapper. The package and error-report fields are provisional. */
typedef struct { int descriptor, size; } Record;
extern unsigned char D_01f1f580[];
extern int D_0037a8f0, D_0037a904;
extern char D_003c3198[], D_003c31c0[];

extern void *memset(void *, int, unsigned int);
extern void htci_clear_file_list(void);
extern void htci_wait_disc_read(void);
extern void htci_close_file_list(void);
extern int htci_read_list_file(const char *, void *);
extern int debug_printf(const char *, ...);
extern void htci_call_error_callback(int, const char *);
extern int htci_parse_file_list(Record *, void *, unsigned int, int);
extern int htci_cache_file_list(Record *, int);

unsigned int htci_load_dir_info(const char *name, Record *table, unsigned int size)
{
    unsigned char *scratch = D_01f1f580;
    int count;

    memset(scratch, 0, 0x1000);
    if (!D_0037a8f0)
        htci_clear_file_list();
    htci_wait_disc_read();
    htci_close_file_list();

    if (!name || !table || !size)
        return 0;
    if (!htci_read_list_file(name, scratch)) {
        if (D_0037a904 != 2)
            debug_printf(D_003c3198, name);
        htci_call_error_callback(0, D_003c31c0);
        return 0;
    }
    count = htci_parse_file_list(table, scratch, size / 8, 0x101);
    return htci_cache_file_list(table, count) * 8u;
}
