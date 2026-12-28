/* Device registry layout and method signatures inferred from cvFs diagnostics. */
typedef struct Ops Ops;
typedef struct { Ops *ops; char name[12]; } Device;
extern Device D_01f1e020[32];
extern unsigned strlen(const char *);
extern int strncmp(const char *, const char *, unsigned);
extern void cvfs_report_error(const char *, ...);
extern char D_003c1850[];

void cvFsDelDev(const char *name)
{
    unsigned i;
    unsigned size;
    if (!name) {
        cvfs_report_error(D_003c1850);
        return;
    }
    size = strlen(name);
    for (i = 0; i < 32; ++i) {
        if (strncmp(name, D_01f1e020[i].name, size) == 0) {
            D_01f1e020[i].name[0] = 0;
            return;
        }
    }
}

