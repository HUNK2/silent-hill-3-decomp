typedef struct {
    unsigned char prefix[0x18];
    int (*invoke)(void *);
} Operations;

typedef struct {
    const Operations *operations;
    void *context;
} Handle;

extern char D_003c19f0[];
extern char D_003c1a10[];
extern void cvfs_report_error(const char *, ...);

int cvFsSeek(const Handle *handle)
{
    int result;
    if (!handle) {
        cvfs_report_error(D_003c19f0);
        return 0;
    }
    if (handle->operations->invoke) {
        result = handle->operations->invoke(handle->context);
    } else {
        result = 0;
        cvfs_report_error(D_003c1a10);
    }
    return result;
}

