typedef struct {
    int reserved0;
    const char *volatile name;
    int reserved1[3];
} Request;

typedef struct {
    char reserved0[0x44];
    int (*legacy)(void);
    char reserved1[0x18];
    int (*volatile operate)(Request *, int, void *, void *);
} Device;

typedef struct {
    Device *device;
    char name[12];
} Entry;

extern Entry D_01f1e020[32];
extern int strlen(const char *);
extern int strncmp(const char *, const char *, unsigned);
extern int cvfs_has_volume_support(const char *);

int FUN_00202a78(const char *name)
{
    int i = 0;
    int result = 0;
    unsigned length = strlen(name);
    Request request;
    for (; i < 32; ++i) {
        Device *device;
        if (strncmp(name, D_01f1e020[i].name, length) != 0)
            continue;
        device = D_01f1e020[i].device;
        if (cvfs_has_volume_support(name)) {
            if (!device || !device->operate)
                continue;
            request.name = name;
            result = device->operate(&request, 4, 0, 0);
        } else {
            if (!device || !device->legacy)
                continue;
            result = device->legacy();
        }
        break;
    }
    return result;
}
