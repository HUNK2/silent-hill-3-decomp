typedef struct {
    unsigned char prefix[0x64];
    int (*invoke)(void *);
} Operations;

typedef struct {
    const Operations *operations;
    void *context;
} Handle;

extern char D_003c2128[];
extern char D_003c2148[];
extern void cvfs_report_error(const char *, ...);

int cvFsOptFn2(const Handle *handle)
{
    int result = 0;
    if (!handle) {
        cvfs_report_error(D_003c2128);
        return 0;
    }
    if (handle->operations->invoke) {
        result = handle->operations->invoke(handle->context);
    } else {
        cvfs_report_error(D_003c2148);
    }
    return result;
}
