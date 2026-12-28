typedef struct {
    unsigned char prefix[0x1c];
    int (*invoke)(void *);
} Operations;

typedef struct {
    const Operations *operations;
    void *context;
} Handle;

extern char D_003c19b8[];
extern char D_003c19d8[];
extern void cvfs_report_error(const char *, ...);

int cvFsTell(const Handle *handle)
{
    int result;
    if (!handle) {
        cvfs_report_error(D_003c19b8);
        return 0;
    }
    if (handle->operations->invoke) {
        result = handle->operations->invoke(handle->context);
    } else {
        result = 0;
        cvfs_report_error(D_003c19d8);
    }
    return result;
}

