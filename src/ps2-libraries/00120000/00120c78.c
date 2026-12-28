/* The field layout is known from the masks; the device meanings are provisional. */
typedef union {
    unsigned long long word;
    struct {
        unsigned long long kind : 14;
        unsigned long long mode : 2;
        unsigned long long command : 8;
        unsigned long long request : 8;
        unsigned long long reserved : 32;
    } bits;
} Control;

extern int sceDbcReceiveData(int, unsigned long long, int *, unsigned char *);

int sceVibGetProfile(int channel, unsigned char *output)
{
    /* The target supplies no initial count; its request-side use is unresolved. */
    Control control;
    int count;
    int status;
    control.bits.kind = 2;
    control.bits.mode = 2;
    control.bits.command = 3;
    control.bits.request = 1;
    status = sceDbcReceiveData(channel, control.word, &count, output);
    if (status < 0)
        return status;
    return count;
}


