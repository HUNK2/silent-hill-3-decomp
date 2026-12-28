/* File-device operation slots and diagnostic prototypes inferred from callers. */
typedef struct {
    void (*reserved0[11])(void);
    int (*status)(void *);
    void (*reserved12[12])(void);
    int (*control)(void *, int, void *, void *);
} Ops;
typedef struct { Ops *ops; void *context; } Handle;
extern void cvfs_report_error(const char *, ...);
extern char D_003c2428[];

int cvFsGetFsys64Info(Handle *h)
{
    int result = 0;
    if (!h) {
        cvfs_report_error(D_003c2428);
        return 0;
    }
    if (h->ops->control)
        result = h->ops->control(h->context, 299, 0, 0);
    return result;
}

