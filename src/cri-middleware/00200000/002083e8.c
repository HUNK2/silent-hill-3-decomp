/* Reads at most one 4096-byte directory listing block from a host file. */
extern void *memset(void *, int, unsigned int);
extern void htci_make_full_path(const char *, char *);
extern void svm_lock(void), svm_unlock(void), srd_set_trace_code(int);
extern int sceOpen(const char *, int, ...);
extern int sceLseek(int, int, int);
extern int sceRead(int, void *, unsigned int);
extern int sceClose(int);

int htci_read_list_file(const char *path, void *output)
{
    char name[256];
    int fd, length, result;
    memset(name, 0, sizeof(name));
    htci_make_full_path(path, name);
    svm_lock();
    srd_set_trace_code(0xdac);
    fd = sceOpen(name, 1);
    srd_set_trace_code(0xdad);
    svm_unlock();
    if (fd < 0)
        return 0;

    svm_lock();
    srd_set_trace_code(0xe10);
    length = sceLseek(fd, 0, 2);
    srd_set_trace_code(0xe11);
    svm_unlock();
    if (length < 0)
        return 0;

    svm_lock();
    srd_set_trace_code(0xe74);
    result = sceLseek(fd, 0, 0);
    srd_set_trace_code(0xe75);
    svm_unlock();
    if (length > 4096)
        length = 4096;
    if (result < 0)
        return 0;

    svm_lock();
    srd_set_trace_code(0xed8);
    result = sceRead(fd, output, length);
    srd_set_trace_code(0xed9);
    svm_unlock();
    if (result < 0) {
        svm_lock();
        srd_set_trace_code(0xf3c);
        sceClose(fd);
        srd_set_trace_code(0xf3d);
        svm_unlock();
        return 0;
    }
    svm_lock();
    srd_set_trace_code(0xf6e);
    sceClose(fd);
    srd_set_trace_code(0xf6f);
    svm_unlock();
    return 1;
}
