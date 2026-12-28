/* Sector length is inferred from the diagnostic name. */
typedef void (*Operation)(void *, int);
typedef struct { Operation *ops; void *instance; } Handle;
extern char D_003c1d08[], D_003c1d28[];
extern void cvfs_report_error(const char *, ...);

void candidate(Handle *p, int bytes)
{
    if (!p) cvfs_report_error(D_003c1d08);
    else if (p->ops[13]) p->ops[13](p->instance, bytes);
    else cvfs_report_error(D_003c1d28);
}
