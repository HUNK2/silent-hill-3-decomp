typedef struct {
    unsigned short length;
    char reserved[5];
    char version;
    unsigned result;
    char data[256];
} Packet;
typedef struct {
    volatile int handle;
    volatile int size;
    int reserved;
    volatile int busy;
    Packet *packet;
} Client;

extern Client D_003c95d0;
extern Packet D_003c9600;
extern void DIntr(void), EIntr(void);
extern int sceDeci2ReqSend(int, int);
extern void sceDeci2Poll(int);

/* Send console text, expanding line feeds, and wait for completion. */
int tty_write_packet(const char *data, int size)
{
    Packet *packet;
    char *out;
    int copied = 0;
    int bytes = 0;

    if (D_003c95d0.busy)
        return -1;
    DIntr();
    D_003c95d0.busy = 1;
    packet = (Packet *)((unsigned)&D_003c9600 | 0x20000000u);
    D_003c95d0.packet = packet;
    out = packet->data;
    while (size--) {
        if (*data == '\n') {
            *out++ = '\r';
            if (++bytes >= 256)
                break;
        }
        *out++ = *data++;
        ++bytes;
        ++copied;
        if (bytes >= 256)
            break;
    }
    D_003c95d0.size = bytes + 12;
    packet->length = D_003c95d0.size;
    if (sceDeci2ReqSend(D_003c95d0.handle, packet->version) < 0) {
        *(int *)&D_003c95d0.busy = 0;
        EIntr();
        return -1;
    }
    while (D_003c95d0.busy)
        sceDeci2Poll(D_003c95d0.handle);
    EIntr();
    return copied;
}
