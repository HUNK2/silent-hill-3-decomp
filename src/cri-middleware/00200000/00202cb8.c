extern int D_003785f0; extern int cvfs_call_error_callback(int *,int,int);
/* SH3_CONTEXT 0x00201700 */
int cvfs_report_error(const char *x){return cvfs_call_error_callback(&D_003785f0,(int)x,0);}
typedef int (*Operation)(char *);
typedef struct { Operation methods[21]; } Ops;

extern void cvfs_split_path(char *, char *, const char *);
extern Ops *cvfs_resolve_device(char *, char *, const char *);
extern char D_003c1f08[], D_003c1f58[], D_003c1f78[];

int cvFsMakeDir(const char *input)
{
    char label[48], path[48];
    Ops *ops;
    Operation operation;
    if (!input) {
        cvfs_report_error(D_003c1f08);
        return -1;
    }
    cvfs_split_path(label, path, input);
    if (!*path) {
        cvfs_report_error(D_003c1f08);
        return -1;
    }
    ops = cvfs_resolve_device(label, path, input);
    if (ops)
        operation = ops->methods[20];
    else {
        cvfs_report_error(D_003c1f58);
        /* The original diagnostic precedes the unconditional table access. */
        operation = ops->methods[20];
    }
    if (operation)
        return operation(path);
    cvfs_report_error(D_003c1f78);
    return -1;
}
