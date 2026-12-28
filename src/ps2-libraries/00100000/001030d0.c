/* SIF command interrupt handler: copies the received packet to the stack
 * and dispatches it to the system or user handler table. */
typedef struct {
    volatile unsigned char bytes;
    unsigned char reserved[7];
    volatile int command;
    int option;
} PacketHeader;

typedef struct {
    void (*receive)(void *, void *);
    void *arg;
} Handler;

typedef struct {
    PacketHeader *incoming;
    int reserved[2];
    Handler *system;
    int systemCount;
    Handler *user;
    int userCount;
} Channel;

extern Channel D_003c99d8;
extern void EIntr(void);
extern int isceSifSetDChain(void);

int sif_cmd_interrupt_handler(void)
{
    sh3_block packet[7];
    Channel *channel = &D_003c99d8;
    PacketHeader *header;
    sh3_block *source;
    void (*receive)(void *, void *);
    int size, i;

    EIntr();
    header = channel->incoming;
    size = header->bytes & 0xff;
    if (size == 0)
        return 0;
    size = (size + 15) / 16;
    header->bytes = 0;
    source = (sh3_block *)header;
    for (i = 0; i < size; i++) {
        sh3_block_copy(&packet[i], source);
        source++;
    }

    isceSifSetDChain();
    header = (PacketHeader *)packet;
    if (header->command < 0) {
        size = header->command & 0x7fffffff;
        if (size < channel->systemCount) {
            receive = channel->system[size].receive;
            if (receive)
                receive(packet, channel->system[size].arg);
        }
    } else {
        size = header->command;
        if (size < channel->userCount) {
            receive = channel->user[size].receive;
            if (receive)
                receive(packet, channel->user[size].arg);
        }
    }
    sh3_ee_sync_enable();
    return 0;
}
