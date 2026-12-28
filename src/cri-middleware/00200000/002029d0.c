/* cvFs operation number and path array extents inferred from call sites. */
typedef int (*Operation)(char *);
typedef struct { Operation methods[17]; } Ops;
extern void cvfs_report_error(const char *, ...);
extern void cvfs_split_path(char *, char *, char *);
extern Ops *cvfs_resolve_device(char *, char *, char *);
extern char D_003c1e20[], D_003c1e70[], D_003c1e98[];

int cvFsIsExistFile(char *input)
{
    char label[304], path[304];
    Ops *ops;
    cvfs_split_path(label, path, input);
    if (!*path) {
        cvfs_report_error(D_003c1e20);
        return 0;
    }
    ops = cvfs_resolve_device(label, path, input);
    /* This diagnostic is followed by an unconditional access in the binary. */
    if (!ops)
        cvfs_report_error(D_003c1e70);
    if (ops->methods[16])
        return ops->methods[16](path);
    cvfs_report_error(D_003c1e98);
    return 0;
}

