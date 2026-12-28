/* Diagnostics identify the device and volume names. Request layout is provisional. */
typedef struct {
    int type;
    void *volume;
    void *info;
    int reserved[2];
} Request;

typedef struct {
    unsigned char reserved[96];
    void *operate;
} Device;

extern const char D_003c2300[], D_003c2330[], D_003c2360[];
extern Device *cvfs_find_device(const char *);
extern void cvfs_report_error(const char *);
extern void *memset(void *, int, unsigned int);

int cvFsGetVolumeInfo(const char *deviceName, const char *volumeName, void *info)
{
    Request request;
    Device *device;
    if (deviceName == 0) {
        cvfs_report_error(D_003c2300);
        return -1;
    }
    if (volumeName == 0) {
        cvfs_report_error(D_003c2330);
        return -1;
    }
    device = cvfs_find_device(deviceName);
    if (device == 0) {
        cvfs_report_error(D_003c2360);
        return -1;
    }
    memset(&request, 0, sizeof(request));
    request.volume = (void *)volumeName;
    request.info = info;
    if (device->operate != 0)
        return ((int (*)(Request *, int, void *, void *))device->operate)(&request, 5, 0, 0);
    return -1;
}
