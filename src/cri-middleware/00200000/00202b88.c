/* cvFs operation number and path array extents inferred from call sites. */
typedef int (*Operation)(char *, void *, void *);
typedef struct { Operation methods[19]; } Ops;
extern void cvfs_report_error(const char *, ...);
extern void cvfs_split_path(char *, char *, char *);
extern void cvfs_copy_default_device(char *);
extern void cvfs_add_device_prefix(char *, char *);
extern Ops *cvfs_find_device(const char *);
extern char D_003c1e48[];

int FUN_00202b88(char *input, void *a, void *b)
{
    char label[304], path[304];
    Ops *ops;
    int result = 0;
    cvfs_split_path(label, path, input);
    if (!*label) {
        cvfs_copy_default_device(label);
        if (!*label) {
            cvfs_report_error(D_003c1e48);
            return 0;
        }
    }
    cvfs_add_device_prefix(label, path);
    ops = cvfs_find_device(label);
    if (ops && ops->methods[18])
        result = ops->methods[18](input, a, b);
    return result;
}

