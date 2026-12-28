typedef struct DeviceOps DeviceOps;
typedef struct {
    DeviceOps *ops;
    char name[12];
} Device;

extern Device D_01f1e020[32];
extern void cvfs_str_to_upper(char *);
extern DeviceOps *cvfs_find_device(const char *);
extern int strlen(const char *);
extern void *memcpy(void *, const void *, unsigned);

DeviceOps *cvfs_register_device(char *name, DeviceOps *(*create)(void))
{
    DeviceOps *ops;
    int i = 0;
    int length;
    char *destination;
    cvfs_str_to_upper(name);
    ops = create();
    if (cvfs_find_device(name))
        return ops;
    for (; i < 32; ++i) {
        if (!D_01f1e020[i].name[0])
            break;
    }
    if (i == 32)
        return 0;
    D_01f1e020[i].ops = ops;
    destination = D_01f1e020[i].name;
    length = strlen(name);
    memcpy(destination, name, length + 1);
    return ops;
}
