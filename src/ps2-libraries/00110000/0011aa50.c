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

/* Return the high count bits without advancing the saved bit position. */
unsigned mpeg_peek_bits(Device *device, int count)
{
    if (device->command_kind || device->remaining_bits < count) {
        int wait = 0;
        long long sample;
        while ((*(volatile unsigned *)0x10002010 & 0x80004000u) == 0x80000000u) {
            if (wait++ > 5000) {
                mpeg_call_no_data_callback(device->callback_owner);
                wait = 0;
            }
        }
        *(volatile unsigned *)0x10002000 = 0x40000000u;
        device->command_kind = D_0034cf20[4];
        sample = mpeg_ipu_wait_result(device);
        device->sample = (unsigned)sample;
        device->remaining_bits = 32;
    }
    return device->sample >> (32 - count);
}
