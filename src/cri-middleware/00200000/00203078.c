/* The diagnostics identify the device name and image handle. */
typedef struct {
    void *volatile image;
    int reserved[4];
} Volume;

typedef struct {
    char reserved[0x60];
    int (*volatile operate)(Volume *, int, void *, void *);
} Device;

extern Device *cvfs_find_device(const char *);
extern void *memset(void *, int, unsigned);
extern void cvfs_report_error(const char *);
extern const char D_003c2168[], D_003c2190[], D_003c21c0[];

int cvFsSetCurVolume(const char *name, void *image)
{
    Volume volume;
    Device *device;
    int (*operate)(Volume *, int, void *, void *);
    if (!name) {
        cvfs_report_error(D_003c2168);
        return -1;
    }
    if (!image) {
        cvfs_report_error(D_003c2190);
        return -1;
    }
    device = cvfs_find_device(name);
    if (!device) {
        cvfs_report_error(D_003c21c0);
        return -1;
    }
    memset(&volume, 0, sizeof(volume));
    volume.image = image;
    operate = device->operate;
    if (operate)
        return operate(&volume, 1, 0, 0);
    return -1;
}
