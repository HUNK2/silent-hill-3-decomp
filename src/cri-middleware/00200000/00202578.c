extern int D_003785f0;
extern int cvfs_call_error_callback(int *, int, int);

/* SH3_CONTEXT 0x00201700 */
int cvfs_report_error(const char *message)
{
    return cvfs_call_error_callback(&D_003785f0, (int)message, 0);
}

typedef struct {
    char reserved[0x5c];
    int (*size)(char *, int);
} DeviceOps;

extern void cvfs_split_path(char *, char *, const char *);
extern DeviceOps *cvfs_resolve_device(char *, char *, const char *);
extern const char D_003c1bb0[], D_003c1c08[], D_003c1c30[];

int cvFsGetFileSizeEx(const char *input, int mode)
{
    char device[304], path[304];
    DeviceOps *ops;
    int (*size)(char *, int);

    if (!input) {
        cvfs_report_error(D_003c1bb0);
        return 0;
    }
    cvfs_split_path(device, path, input);
    if (!*path) {
        cvfs_report_error(D_003c1bb0);
        return 0;
    }
    ops = cvfs_resolve_device(device, path, input);
    if (ops) {
        size = ops->size;
    } else {
        cvfs_report_error(D_003c1c08);
        /* The original diagnostic precedes the unconditional table access. */
        size = ops->size;
    }
    if (size)
        return size(path, mode);
    cvfs_report_error(D_003c1c30);
    return 0;
}
