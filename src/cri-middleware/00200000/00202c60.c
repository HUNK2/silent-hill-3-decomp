/* Callback and handle layout are inferred from register use. */
typedef int (*Operation)(void *);
typedef struct { Operation *ops; void *instance; } Handle;
extern char D_003c1eb8[], D_003c1ee0[];
extern void cvfs_report_error(const char *, ...);

int candidate(Handle *p)
{
    if (!p) {
        cvfs_report_error(D_003c1eb8);
    } else {
        if (p->ops[19]) return p->ops[19](p->instance);
        cvfs_report_error(D_003c1ee0);
    }
    return 0;
}
