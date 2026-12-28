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
extern char D_003c1980[], D_003c19a0[];
extern void cvfs_free_handle(Handle *);

void cvFsClose(Handle *h)
{
    if (!h) {
        cvfs_report_error(D_003c1980);
        return;
    }
    if (h->ops->close) {
        h->ops->close(h->context);
        cvfs_free_handle(h);
        return;
    } else {
        cvfs_report_error(D_003c19a0);
    }
}

