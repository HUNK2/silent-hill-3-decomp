/* Command and status fields are named for this transaction. */
typedef struct CallbackOwner CallbackOwner;
typedef struct {
    unsigned char reserved0[0x11c];
    int finished;
    unsigned char reserved1[0x6f8];
    int command_kind;
    unsigned char reserved2[0x1c];
    int sample;
    unsigned remaining_bits;
    unsigned char reserved3[0x18];
    CallbackOwner *callback_owner;
} Device;
extern void mpeg_call_no_data_callback(CallbackOwner *);
extern int D_0034cf20[];

short mpeg_ipu_decode_vlc(Device *device, unsigned mode)
{
    int after_wait = 0;
    int before_wait = 0;
    unsigned command;
    unsigned bit_count;
    long long status, sample;

    while ((*(volatile unsigned *)0x10002010 & 0x80004000u) == 0x80000000u) {
        if (before_wait++ > 5000) {
            mpeg_call_no_data_callback(device->callback_owner);
            before_wait = 0;
        }
    }
    command = (mode << 26) | 0x30000000u;
    *(volatile unsigned *)0x10002000 = command;
    device->command_kind = D_0034cf20[(int)command >> 28];
    while ((status = *(volatile long long *)0x10002000) < 0) {
        if (after_wait++ > 5000) {
            after_wait = 0;
            mpeg_call_no_data_callback(device->callback_owner);
        }
    }
    bit_count = *(volatile unsigned *)0x10002020;
    sample = *(long long *)0x10002030;
    device->sample = (int)sample;
    if (sample < 0)
        device->remaining_bits = -(bit_count & 31u) & 31u;
    else
        device->remaining_bits = 32;
    device->finished = !(int)status;
    return (short)status;
}





