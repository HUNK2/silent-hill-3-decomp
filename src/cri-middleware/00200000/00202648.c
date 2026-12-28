/* Backend callback signature is inferred from the call-site registers. */
typedef int (*Callback)(void *, int, int, int);
typedef struct { Callback *ops; void *instance; } Handle;
extern char D_003c1c50[];
extern void cvfs_report_error(const char *, ...);

int candidate(Handle *p)
{
    int result;

    if (!p) {
        cvfs_report_error(D_003c1c50);
        return -1;
    }
    result = 0x7fffffff;
    if (p->ops[24]) result = p->ops[24](p->instance, 300, 0, 0);
    return result;
}
