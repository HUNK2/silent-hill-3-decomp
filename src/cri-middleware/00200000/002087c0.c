/* Cache header and lookup records are provisional. */
typedef struct { int handle; unsigned int length; } CachedFile;
typedef struct {
    CachedFile *files;
    unsigned int count, recordCount, nameBytes;
} Cache;

extern Cache D_0037a8f0;
extern int D_0037a904;
extern const char D_003c3138[], D_003c3160[], D_003c3180[];
extern void htci_make_full_path(const char *, char *);
extern void svm_lock(void), svm_unlock(void), srd_set_trace_code(int), htci_clear_file_list(void);
extern int sceClose(int);
extern void debug_printf(const char *, ...);

int htci_close_file_list(void)
{
    CachedFile *files;
    unsigned int count, i;
    int closed = 0;
    char filename[256];

    files = D_0037a8f0.files;
    if (files == 0)
        return 0;
    count = D_0037a8f0.count;
    i = 0;
    if (count != 0) {
        do {
            unsigned int offset = D_0037a8f0.recordCount * sizeof(CachedFile);
            const char *name = (const char *)files + (offset + (D_0037a8f0.nameBytes * i + i));
            int result;
            htci_make_full_path(name, filename);
            if (*name != 0) {
                svm_lock();
                srd_set_trace_code(0x1068);
                result = sceClose(files[i].handle);
                srd_set_trace_code(0x1069);
                svm_unlock();
                if (result < 0) {
                    if (D_0037a904 != 2)
                        debug_printf(D_003c3138, filename);
                } else {
                    ++closed;
                    if (D_0037a904 != 2)
                        debug_printf(D_003c3160, filename);
                }
            }
        } while (++i < count);
    }
    if (D_0037a904 != 2)
        debug_printf(D_003c3180, closed);
    htci_clear_file_list();
    return 1;
}







