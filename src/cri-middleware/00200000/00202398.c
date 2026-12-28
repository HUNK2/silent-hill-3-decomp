typedef void (*Operation)(void *);
typedef struct { Operation *ops; void *instance; } Handle;
extern char D_003c1a98[],D_003c1ab8[];
extern void cvfs_report_error(const char *,...);

void candidate(Handle *p)
{
    if(!p) cvfs_report_error(D_003c1a98);
    else if(p->ops[10]) p->ops[10](p->instance);
    else cvfs_report_error(D_003c1ab8);
}
