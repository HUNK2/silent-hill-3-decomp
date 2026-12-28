extern int D_003785f0;
extern int cvfs_call_error_callback(int *, int, int);

/* SH3_CONTEXT 0x00201700 */
int cvfs_report_error(const char *message)
{
    return cvfs_call_error_callback(&D_003785f0, (int)message, 0);
}

typedef struct {
    void (*reserved[2])(void);
    int (*size)(char *);
} DeviceOps;

extern void cvfs_split_path(char *, char *, const char *);
extern DeviceOps *cvfs_resolve_device(char *, char *, const char *);
extern const char D_003c1b18[], D_003c1b68[], D_003c1b90[];

int cvFsGetFileSize(const char *input)
{
    char device[304], path[304];
    DeviceOps *ops;
    int (*size)(char *);

    if (input == 0) {
        cvfs_report_error(D_003c1b18);
        return 0;
    }
    cvfs_split_path(device, path, input);
    if (path[0] == 0) {
        cvfs_report_error(D_003c1b18);
        return 0;
    }
    ops = cvfs_resolve_device(device, path, input);
    if (ops) {
        size = ops->size;
    } else {
        cvfs_report_error(D_003c1b68);
        /* The original diagnostic precedes the unconditional table access. */
        size = ops->size;
    }
    if (size)
        return size(path);
    cvfs_report_error(D_003c1b90);
    return 0;
}
