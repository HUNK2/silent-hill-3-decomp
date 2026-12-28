/* Diagnostics identify the device and volume names. Request layout is provisional. */
typedef struct {
    int type;
    const char *volatile volume;
    int reserved[3];
} Request;

typedef struct {
    unsigned char reserved[96];
    int (*volatile operate)(Request *, int, void *, void *);
} Device;

extern const char D_003c2288[], D_003c22b0[], D_003c22d8[];
extern Device *cvfs_find_device(const char *);
extern void cvfs_report_error(const char *);
extern void *memset(void *, int, unsigned int);

int cvFsDelVolume(const char *deviceName, const char *volumeName)
{
    Request request;
    Device *device;
    int (*operate)(Request *, int, void *, void *);
    if (deviceName == 0) {
        cvfs_report_error(D_003c2288);
        return -1;
    }
    if (volumeName == 0) {
        cvfs_report_error(D_003c22b0);
        return -1;
    }
    device = cvfs_find_device(deviceName);
    if (device == 0) {
        cvfs_report_error(D_003c22d8);
        return -1;
    }
    memset(&request, 0, sizeof(request));
    request.volume = volumeName;
    operate = device->operate;
    if (operate != 0)
        return operate(&request, 3, 0, 0);
    return -1;
}
