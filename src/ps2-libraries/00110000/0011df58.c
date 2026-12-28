/* The device shadow fields and helper result type are provisional. */
typedef struct {
    unsigned char reserved0[0xb0];
    unsigned mode;
    unsigned char reserved1[0xd8 - 0xb4];
    unsigned address;
    unsigned progress;
    unsigned pending;
    unsigned count;
} DeviceShadow;
typedef struct { unsigned char reserved[0x40]; DeviceShadow *shadow; } Device;

extern int mpeg_decode_to_output(Device *);

int sceMpegGetPicture(Device *device, unsigned address, unsigned count)
{
    DeviceShadow *shadow = device->shadow;
    address = (address & 0x0fffffffu) | 0x20000000u;
    shadow->mode = 1;
    shadow->address = address;
    shadow->count = count;
    shadow->pending = 0;
    shadow->progress = 0;
    return mpeg_decode_to_output(device);
}

