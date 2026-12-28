typedef struct Owner Owner;
typedef struct {
    unsigned char reserved0[0x838];
    unsigned bits;
    int count;
    unsigned char reserved1[0x18];
    Owner *owner;
} Decoder;

extern int mpeg_dispatch_callback(Owner *, int *);
extern void mpeg_ipu_wait_idle(Decoder *);
extern void mpeg_report_error(Decoder *, const char *);
extern int DIntr(void);
extern void EIntr(void);
extern const char D_003bbd40[];

int mpeg_ipu_wait_bdec(Decoder *decoder)
{
    int poll_request[8];
    int reset_request[8];
    int success = 1;
    long long bit_data;
    unsigned bit_position;


    mpeg_ipu_wait_idle(decoder);
    if (*(volatile unsigned *)0x1000b020 != 0 && !(*(volatile unsigned *)0x10002010 & 0x4000)) {
        do {
            if (*(volatile unsigned *)0x1000b420 == 0 && !(*(volatile unsigned *)0x1000b400 & 0x100)) {
                poll_request[0] = 1;
                mpeg_dispatch_callback(decoder->owner, poll_request);
            }
        } while (*(volatile unsigned *)0x1000b020 != 0 && !(*(volatile unsigned *)0x10002010 & 0x4000));
    }
    bit_position = *(volatile unsigned *)0x10002020;
    bit_data = *(long long *)0x10002030;
    decoder->bits = (unsigned)bit_data;
    if (bit_data < 0) {
        unsigned remainder = bit_position & 31;

        decoder->count = remainder ? 32 - remainder : 0;
    } else {
        decoder->count = 32;
    }
    if (*(volatile unsigned *)0x10002010 & 0x4000) {
        int interrupts;

        mpeg_report_error(decoder, D_003bbd40);
        reset_request[0] = 2;
        mpeg_dispatch_callback(decoder->owner, reset_request);
        *(unsigned *)0x10002010 = 0x40000000;
        reset_request[0] = 3;
        mpeg_dispatch_callback(decoder->owner, reset_request);
        interrupts = DIntr();
        *(volatile unsigned *)0x1000f590 = *(volatile unsigned *)0x1000f520 | 0x10000;
        *(volatile unsigned *)0x1000b000 = 0;
        *(volatile unsigned *)0x1000f590 = *(volatile unsigned *)0x1000f520 & ~0x10000;
        if (interrupts)
            EIntr();
        success = 0;
        *(volatile unsigned *)0x1000b020 = 0;
    }
    return success;
}





