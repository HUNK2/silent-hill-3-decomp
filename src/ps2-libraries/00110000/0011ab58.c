typedef struct CallbackOwner CallbackOwner;
typedef struct {
    unsigned char reserved0[0x818];
    int command_kind;
    unsigned char reserved1[0x1c];
    int sample;
    unsigned remaining_bits;
    unsigned char reserved2[0x18];
    CallbackOwner *callback_owner;
} Device;
extern void mpeg_call_no_data_callback(CallbackOwner *);
extern long long mpeg_ipu_wait_result(Device *);
extern int D_0034cf20[];

/* Request a bit skip and refresh the saved sample from the device. */
void mpeg_skip_bits(Device *device, unsigned count)
{
    int wait = 0;
    unsigned command;
    long long sample;

    while ((*(volatile unsigned *)0x10002010 & 0x80004000u) == 0x80000000u) {
        if (wait++ > 5000) {
            mpeg_call_no_data_callback(device->callback_owner);
            wait = 0;
        }
    }
    command = count | 0x40000000u;
    *(volatile unsigned *)0x10002000 = command;
    device->command_kind = D_0034cf20[command >> 28];
    sample = mpeg_ipu_wait_result(device);
    device->sample = (int)sample;
    device->remaining_bits = 32;
}

