typedef struct CallbackOwner CallbackOwner;
typedef struct {
    unsigned char reserved0[0x818];
    int command_kind;
    unsigned char reserved1[0x1c];
    unsigned sample;
    int remaining_bits;
    unsigned char reserved2[0x18];
    CallbackOwner *callback_owner;
} Device;
extern void mpeg_call_no_data_callback(CallbackOwner *);
extern long long mpeg_ipu_wait_result(Device *);
extern int D_0034cf20[];

/* Extract the high count bits and advance the device bit position. */
unsigned mpeg_get_bits(Device *device, int count)
{
    int wait = 0;
    unsigned command, result;
    while ((*(volatile unsigned *)0x10002010 & 0x80004000u) == 0x80000000u) {
        if (wait++ > 5000) {
            mpeg_call_no_data_callback(device->callback_owner);
            wait = 0;
        }
    }
    if (device->command_kind || device->remaining_bits < count) {
        *(volatile unsigned *)0x10002000 = 0x40000000u;
        device->command_kind = D_0034cf20[4];
        device->sample = (unsigned)mpeg_ipu_wait_result(device);
    }
    command = (unsigned)count | 0x40000000u;
    result = device->sample >> (32 - count);
    device->remaining_bits = 32;
    *(volatile unsigned *)0x10002000 = command;
    device->command_kind = D_0034cf20[command >> 28];
    device->sample = (unsigned)mpeg_ipu_wait_result(device);
    return result;
}


