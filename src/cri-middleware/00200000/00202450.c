/* File-device operation slots and diagnostic prototypes inferred from callers. */
typedef struct {
    void (*reserved0[11])(void);
    int (*status)(void *);
    void (*reserved12[12])(void);
    int (*control)(void *, int, void *, void *);
} Ops;
typedef struct { Ops *ops; void *context; } Handle;
extern void cvfs_report_error(const char *, ...);
extern char D_003c1ad8[], D_003c1af8[];

int cvFsGetStat(Handle *h)
{
    int status = 3;
    if (!h) {
        cvfs_report_error(D_003c1ad8);
        return 3;
    }
    if (h->ops->status)
        status = h->ops->status(h->context);
    else
        cvfs_report_error(D_003c1af8);
    return status;
}

