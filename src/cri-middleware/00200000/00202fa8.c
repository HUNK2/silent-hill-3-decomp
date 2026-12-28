typedef struct {
    unsigned char prefix[0x60];
    int (*invoke)(void *);
} Operations;

typedef struct {
    const Operations *operations;
    void *context;
} Handle;

extern char D_003c20e8[];
extern char D_003c2108[];
extern void cvfs_report_error(const char *, ...);

int cvFsOptFn1(const Handle *handle)
{
    int result = 0;
    if (!handle) {
        cvfs_report_error(D_003c20e8);
        return 0;
    }
    if (handle->operations->invoke) {
        result = handle->operations->invoke(handle->context);
    } else {
        cvfs_report_error(D_003c2108);
    }
    return result;
}
