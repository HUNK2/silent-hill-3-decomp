/* Device registry layout and method signatures inferred from cvFs diagnostics. */
typedef struct Ops Ops;
typedef struct { Ops *ops; char name[12]; } Device;
extern Device D_01f1e020[32];
extern unsigned strlen(const char *);
extern int strncmp(const char *, const char *, unsigned);

Ops *cvfs_find_device(const char *name)
{
    unsigned i;
    unsigned size;
    size = strlen(name);
    for (i = 0; i < 32; ++i) {
        if (strncmp(name, D_01f1e020[i].name, size) == 0) {
            return D_01f1e020[i].ops;
        }
    }
    return 0;
}

