typedef struct CallbackOwner CallbackOwner;
typedef struct {
    unsigned char reserved[0x858];
    CallbackOwner *callback_owner;
} Device;
extern void mpeg_call_no_data_callback(CallbackOwner *);

/* Return the most recent status word after waiting for either ready flag. */
long long mpeg_ipu_wait_result(Device *device)
{
    int wait = 0;
    long long status;
    while ((status = *(volatile long long *)0x10002000) < 0 &&
           (*(volatile unsigned *)0x10002010 & 0x4000u) == 0) {
        if (wait++ > 5000) {
            mpeg_call_no_data_callback(device->callback_owner);
            wait = 0;
        }
    }
    return status;
}
