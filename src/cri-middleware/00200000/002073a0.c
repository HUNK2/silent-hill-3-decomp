/* Path lookup record fields beyond size are provisional. */
typedef struct {
    unsigned int sector;
    unsigned int size;
    unsigned char other[8];
} FileInfo;

extern char D_0037a7c0[];
extern void htci_lookup_file(const char *, FileInfo *);
extern void htci_make_full_path(const char *, char *);
extern void htci_wait_disc_read(void), srd_wait_and_lock(void), srd_unlock(void);
extern void srd_set_trace_code(int);
extern int sceOpen(const char *, int, ...), sceClose(int);

int htci_is_exist_file(const char *path)
{
    FileInfo info;
    int fd;
    if (path == 0)
        return 0;

    htci_lookup_file(path, &info);
    if (info.size == 0) {
        htci_make_full_path(path, D_0037a7c0);
        htci_wait_disc_read();
        srd_wait_and_lock();
        srd_set_trace_code(0xa28);
        fd = sceOpen(D_0037a7c0, 1);
        srd_set_trace_code(0xa29);
        srd_unlock();
        if (fd < 0)
            return 0;

        srd_wait_and_lock();
        srd_set_trace_code(0xa8c);
        sceClose(fd);
        srd_set_trace_code(0xa8d);
        srd_unlock();
    }
    return 1;
}
