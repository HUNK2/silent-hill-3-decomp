/* File-device operation slots and diagnostic prototypes inferred from callers. */
typedef struct {
    void (*reserved0[5])(void);
    void (*close)(void *);
    void (*reserved6[5])(void);
    int (*status)(void *);
    void (*reserved12[12])(void);
    int (*control)(void *, int, void *, void *);
} Ops;
typedef struct { Ops *ops; void *context; } Handle;
extern void cvfs_report_error(const char *, ...);
extern char D_003c2408[];

unsigned long long cvFsGetNumTr64(Handle *h)
{
    unsigned long long result = 0;
    unsigned high;
    if (!h) {
        cvfs_report_error(D_003c2408);
        return 0;
    }
    if (h->ops->control) {
        high = (unsigned)h->ops->control(h->context, 200, 0, 0);
        result = ((unsigned long long)high << 32) + (unsigned)h->ops->control(h->context, 201, 0, 0);
    }
    return result;
}

