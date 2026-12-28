typedef struct {
    unsigned char priority[3], cycle;
    unsigned short stall_source, stall_dest;
    unsigned short ring_address, ring_mask;
    void *stall_address;
    unsigned ring_offset;
} DmaSetup;
extern const unsigned char D_003bba68[], D_003bba78[], D_003bba88[];
extern DmaSetup D_003cfd00;

int sceDmaPutEnv(const unsigned char *raw)
{
    const DmaSetup *config = (const DmaSetup *)raw;
    unsigned control = *(volatile unsigned *)0x1000e000u;
    unsigned cycle, base;
    unsigned stall, ring, offset;
    stall = *(volatile unsigned *)0x1000e020u;
    ring = *(volatile unsigned *)0x1000e030u;
    base = *(volatile unsigned *)0x1000e050u;
    offset = *(volatile unsigned *)0x1000e040u;
    if (config->priority[0] >= 10)
        return -1;
    if (config->priority[1] >= 10)
        return -2;
    if (config->priority[2] >= 10)
        return -3;
    cycle = config->cycle;
    if (cycle >= 7)
        return -4;
    control = (control & ~0x30u) | (D_003bba68[config->priority[0]] << 4);
    control = (control & ~0xc0u) | (D_003bba78[config->priority[1]] << 6);
    control = (control & ~0x0cu) | (D_003bba88[config->priority[2]] << 2);
    if (cycle) {
        control |= 2;
        control = (control & ~0x300u) | ((*(const volatile unsigned char *)&config->cycle - 1) << 8);
    } else {
        control &= ~2u;
    }
    stall = ((unsigned)config->stall_source << 16) | config->stall_dest;
    ring = ((unsigned)config->ring_mask << 16) | config->ring_address;
    offset = config->ring_offset;
    *(volatile unsigned *)0x1000e000u = control;
    *(volatile unsigned *)0x1000e020u = stall;
    *(volatile unsigned *)0x1000e030u = ring;
    base = (unsigned)config->stall_address;
    *(volatile unsigned *)0x1000e050u = base;
    *(volatile unsigned *)0x1000e040u = offset;
    D_003cfd00 = *config;
    return 0;
}
