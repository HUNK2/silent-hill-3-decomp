/* Diagnostics identify the device and volume names. Request layout is provisional. */
typedef struct {
    int type;
    void *volume;
    int reserved[3];
} Request;

typedef struct {
    unsigned char reserved[96];
    void *operate;
} Device;

extern const char D_003c2388[], D_003c23b0[], D_003c23d8[];
extern Device *cvfs_find_device(const char *);
extern void cvfs_report_error(const char *);
extern void *memset(void *, int, unsigned int);

void cvFsSetDefVol(const char *deviceName, const char *volumeName)
{
    Request request;
    Device *device;
    if (deviceName == 0) {
        cvfs_report_error(D_003c2388);
        return;
    }
    if (volumeName == 0) {
        cvfs_report_error(D_003c23b0);
        return;
    }
    device = cvfs_find_device(deviceName);
    if (device == 0) {
        cvfs_report_error(D_003c23d8);
        return;
    }
    memset(&request, 0, sizeof(request));
    request.volume = (void *)volumeName;
    if (device->operate != 0)
        ((int (*)(Request *, int, void *, void *))device->operate)(&request, 6, 0, 0);
}
