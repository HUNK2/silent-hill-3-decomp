typedef struct Device Device;
typedef struct {
    unsigned char unused[0x24];
    int (*measure)(Device *, int);
} DeviceOps;
struct Device { const DeviceOps *ops; };

typedef struct {
    int reserved;
    Device *device;
    int fields[4];
    int remaining, length;
    int spare[8];
    int total;
} Stream;

extern void cri_lock_enter(void);
extern void cri_lock_leave(void);

void adxstm_set_output_sj(Stream *stream, Device *device)
{
    int first, second;
    stream->device = device;
    cri_lock_enter();
    first = device->ops->measure(device, 0);
    second = device->ops->measure(device, 1);
    stream->total = first + second;
    cri_lock_leave();
    stream->length = stream->remaining = stream->total;
}


