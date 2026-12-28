extern void (*D_0037a4dc)(int,int,int); extern int D_0037a4e0;
/* SH3_CONTEXT 0x00206f40 */
void htci_call_error_callback(int stream, const char *message)
{
    if (D_0037a4dc)
        D_0037a4dc(D_0037a4e0, (int)message, stream);
}

/* Likely returns a cached length or seeks to the end of a file.
   Error handling, the two special file descriptors, and log codes inferred. */
typedef struct { int descriptor,size; } Lookup;
extern const char D_0037a7c0[];
extern int D_0037a904;
extern const char D_003c2da8[],D_003c2dd8[],D_003c2df8[],D_003c2e20[],D_003c2e58[],
            D_003c2e80[],D_003c2eb8[],D_003c2ee8[];
extern void htci_lookup_file(const char *, void *), htci_make_full_path(const char *,char *);
extern void htci_wait_disc_read(void), srd_wait_and_lock(void), srd_unlock(void);
extern void srd_set_trace_code(int);
extern int htci_wait_by_fd(int);
extern int debug_printf(const char *,...),sceOpen(const char *,int,...);
extern int sceClose(int),sceLseek(int,int,int);
static inline int finish(int fd)
{
    int result;
    srd_wait_and_lock();
    srd_set_trace_code(3400);
    result=sceClose(fd);
    srd_set_trace_code(3401);
    srd_unlock();
    return result;
}
int htCiGetFileSize(const char *name)
{
    Lookup entry;
    int fd,size;
    if (!name) {
        htci_call_error_callback(0,D_003c2da8);
        return 0;
    }
    htci_lookup_file(name,&entry);
    if (entry.size) {
        size=entry.size;
        goto done;
    }
    htci_make_full_path(name,D_0037a7c0);
    htci_wait_disc_read();
    srd_wait_and_lock();
    srd_set_trace_code(2800);
    fd=sceOpen(D_0037a7c0,1);
    srd_set_trace_code(2801);
    srd_unlock();
    if (fd<0) {
        if (D_0037a904!=2) debug_printf(D_003c2dd8,D_0037a7c0);
        htci_call_error_callback(0,D_003c2df8);
        return 0;
    }
    if (fd==0x10004) {
        if (D_0037a904!=2) debug_printf(D_003c2e20);
        htci_call_error_callback(0,D_003c2e58);
        return 0;
    }
    if (fd==19) {
        if (D_0037a904!=2) debug_printf(D_003c2e80);
        htci_call_error_callback(0,D_003c2e58);
        return 0;
    }
    htci_wait_by_fd(fd);
    srd_wait_and_lock();
    srd_set_trace_code(3000);
    size=sceLseek(fd,0,2);
    srd_set_trace_code(3001);
    srd_unlock();
    if (size<0) {
        htci_wait_by_fd(fd);
        htci_call_error_callback(0,D_003c2eb8);
        srd_wait_and_lock();
        srd_set_trace_code(2900);
        sceClose(fd);
        srd_set_trace_code(2901);
        srd_unlock();
        return 0;
    }
    htci_wait_by_fd(fd);
    if (finish(fd)<0) {
        htci_call_error_callback(0,D_003c2ee8);
        return 0;
    }
done:
    return size;
}
