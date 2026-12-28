typedef struct {
    unsigned char prefix[0x20];
    int (*invoke)(void *);
} Operations;

typedef struct {
    const Operations *operations;
    void *context;
} Handle;

extern char D_003c1a28[];
extern char D_003c1a48[];
extern void cvfs_report_error(const char *, ...);

int cvFsReqRd(const Handle *handle)
{
    int result;
    if (!handle) {
        cvfs_report_error(D_003c1a28);
        return 0;
    }
    if (handle->operations->invoke) {
        result = handle->operations->invoke(handle->context);
    } else {
        result = 0;
        cvfs_report_error(D_003c1a48);
    }
    return result;
}

