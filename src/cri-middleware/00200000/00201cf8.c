/* Device registry layout and method signatures inferred from cvFs diagnostics. */
typedef struct Ops Ops;
typedef struct { Ops *ops; char name[12]; } Device;
extern Device D_01f1e020[32];
extern int strncmp(const char *, const char *, unsigned);

int cvfs_has_device_name(const char *name, unsigned size)
{
    int i;
    for (i = 0; i < 32; ++i) {
        if (strncmp(name, D_01f1e020[i].name, size) == 0) {
            return 1;
        }
    }
    return 0;
}

