/* The record carries a path and an opaque argument for the first setter. */
typedef struct {
    const char *path;
    unsigned int setting;
} PathRecord;

extern void htci_set_open_mode(unsigned int);
extern void htci_set_root_dir(const char *);

void adx_set_host_fs_params(const PathRecord *record)
{
    if (record) {
        htci_set_open_mode(record->setting);
        htci_set_root_dir(record->path);
    } else {
        htci_set_open_mode(0);
        htci_set_root_dir(0);
    }
}
