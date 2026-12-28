/* The low tag field gives the DMA transfer count before adding the tag itself. */
typedef struct {
    unsigned long long loops : 15;
    unsigned long long reserved : 49;
} PacketTag;

extern const char D_003bbae0[];
extern int kernel_tty_printf(const char *, ...);

int sceGsPutDrawEnv(const PacketTag *tag)
{
    unsigned wait = 0;
    unsigned address = (unsigned)tag;
    while (*(volatile unsigned *)0x1000a000 & 0x100u) {
        if (wait++ > 0x01000000u) {
            kernel_tty_printf(D_003bbae0);
            return -1;
        }
    }
    *(volatile unsigned *)0x1000a020 = tag->loops + 1;
    if ((address & 0x70000000u) == 0x70000000u)
        *(volatile unsigned *)0x1000a010 = (address & 0x0fffffffu) | 0x80000000u;
    else
        *(volatile unsigned *)0x1000a010 = address & 0x0fffffffu;
    *(volatile unsigned *)0x1000a000 = 0x101;
    return 0;
}
