/* File-device operation slots and diagnostic prototypes inferred from callers. */
typedef struct {
    void (*reserved0[11])(void);
    int (*status)(void *);
    void (*reserved12[12])(void);
    int (*control)(void *, int, void *, void *);
} Ops;
typedef struct { Ops *ops; void *context; } Handle;
extern void cvfs_report_error(const char *, ...);
typedef struct { Ops *ops; char name[12]; } Device;
extern Device D_01f1e020[];
extern char D_003c20c8[];

const char *cvFsGetDevName(Handle *h)
{
    int i;
    if (!h) {
        cvfs_report_error(D_003c20c8);
        return 0;
    }
    /* A valid handle belongs to one of the 32 registered devices. */
    for (i = 0; i < 32; ++i) {
        if (D_01f1e020[i].ops == h->ops)
            break;
    }
    return D_01f1e020[i].name;
}

