typedef struct {
    void *volatile image;
    const char *volatile name;
    int reserved[3];
} Volume;

typedef struct {
    char reserved[0x60];
    int (*volatile volume)(Volume *, int, int, int);
} Device;

extern Device *cvfs_find_device(const char *);
extern void *memset(void *, int, unsigned);
extern void cvfs_report_error(const char *, ...);
extern const char D_003c21e8[], D_003c2210[], D_003c2238[], D_003c2260[];

int cvFsAddVolume(const char *deviceName, const char *volumeName, void *image)
{
    Device *device;
    Volume volume;
    int (*operation)(Volume *, int, int, int);
    if (!deviceName) {
        cvfs_report_error(D_003c21e8);
        return -1;
    }
    if (!volumeName) {
        cvfs_report_error(D_003c2210);
        return -1;
    }
    if (!image) {
        cvfs_report_error(D_003c2238);
        return -1;
    }
    device = cvfs_find_device(deviceName);
    if (!device) {
        cvfs_report_error(D_003c2260);
        return -1;
    }
    memset(&volume, 0, sizeof(volume));
    volume.image = image;
    volume.name = volumeName;
    operation = device->volume;
    if (operation)
        return operation(&volume, 2, 0, 0);
    return -1;
}
