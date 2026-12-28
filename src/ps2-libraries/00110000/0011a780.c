typedef struct CallbackOwner CallbackOwner;
typedef struct {
    unsigned char reserved[0x858];
    CallbackOwner *callback_owner;
} Device;
extern void mpeg_call_no_data_callback(CallbackOwner *);

/* Notify the callback after each prolonged wait for the device status. */
void mpeg_ipu_wait_idle(Device *device)
{
    int wait = 0;
    while ((*(volatile unsigned *)0x10002010 & 0x80004000u) == 0x80000000u) {
        if (wait++ > 5000) {
            mpeg_call_no_data_callback(device->callback_owner);
            wait = 0;
        }
    }
}
