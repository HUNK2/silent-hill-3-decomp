typedef struct {
    unsigned char prefix[0x30];
    int (*invoke)(void *);
} Operations;

typedef struct {
    const Operations *operations;
    void *context;
} Handle;

extern char D_003c1cc8[];
extern char D_003c1ce8[];
extern void cvfs_report_error(const char *, ...);

int cvFsGetSctLen(const Handle *handle)
{
    int result = 0;
    if (!handle) {
        cvfs_report_error(D_003c1cc8);
        return 0;
    }
    if (handle->operations->invoke) {
        result = handle->operations->invoke(handle->context);
    } else {
        cvfs_report_error(D_003c1ce8);
    }
    return result;
}
