/* Control-field names and the initial request count are provisional. */
typedef union {
    unsigned low;
    struct {
        unsigned long long kind : 14;
        unsigned long long mode : 2;
        unsigned long long command : 8;
        unsigned long long request : 8;
        unsigned long long reserved : 32;
    } bits;
} Control;

typedef struct {
    int state, ready;
    unsigned char reserved[8];
    unsigned char table[0x320];
} Channel;

extern Channel D_003cff40[];
extern int pad_update_dep_number(int);
extern int sceDbcReceiveData(int, int, int *, unsigned char *);
extern int pad_build_button_layout(unsigned char *, void *);

int scePad2GetButtonProfile(int channel, unsigned char *output)
{
    Control control;
    int count;
    int status;

    if (!D_003cff40[channel].ready && pad_update_dep_number(channel) < 0)
        return -1;
    control.bits.kind = 2;
    control.bits.mode = 3;
    control.bits.command = 2;
    control.bits.request = 1;
    status = sceDbcReceiveData(channel, (int)control.low, &count, output);
    if (status >= 0) {
        pad_build_button_layout(output, D_003cff40[channel].table);
        status = count;
    }
    return status;
}
