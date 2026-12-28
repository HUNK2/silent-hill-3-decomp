typedef union {
    unsigned long long packed;
    struct {
        unsigned char bytes;
        unsigned rest : 24;
        unsigned value;
    } fields;
} Header;

typedef struct {
    Header header;
    unsigned command, reserved, length, value;
    char path[80];
} Packet;

typedef struct {
    void *source, *destination;
    unsigned bytes, flags;
} Transfer;

extern Packet D_003ccfc0;
extern void sceSifStopDma(void);
extern void *sceSifGetReg(unsigned);
extern void sceSifWriteBackDCache(void *, int);
extern void sceSifSetReg(unsigned, unsigned);
extern int sceSifSetDma(Transfer *, int);

int sceSifResetIop(const char *path, unsigned value)
{
    Transfer transfer;
    void *destination;
    int i;

    sceSifStopDma();
    destination = sceSifGetReg(0x80000000u);
    D_003ccfc0.value = value;
    for (i = 0; path[i]; ++i)
        D_003ccfc0.path[i] = path[i];
    D_003ccfc0.header.fields.value = 0;
    D_003ccfc0.header.fields.rest = 0;
    D_003ccfc0.length = i;
    D_003ccfc0.command = 0x80000003u;
    D_003ccfc0.header.fields.bytes = sizeof(Packet);
    transfer.source = &D_003ccfc0;
    transfer.destination = destination;
    transfer.bytes = sizeof(Packet);
    transfer.flags = 0x44;
    sceSifWriteBackDCache(&D_003ccfc0, sizeof(Packet));
    sceSifSetReg(4, 0x40000);
    if (sceSifSetDma(&transfer, 1)) {
        sceSifSetReg(4, 0x10000);
        sceSifSetReg(4, 0x20000);
        sceSifSetReg(0x80000002u, 0);
        sceSifSetReg(0x80000000u, 0);
        return 1;
    }
    return 0;
}
