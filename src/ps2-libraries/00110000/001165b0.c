typedef struct {
    unsigned char reserved[6];
    short mode;
} DisplayConfig;
extern const DisplayConfig *sceGsGetGParam(void);

/* The two display modes use different 64-bit register layouts. */
void sceGsPutDispEnv(const unsigned long long *config)
{
    if (sceGsGetGParam()->mode == 1) {
        *(volatile unsigned long long *)0x12000000 = config[0];
        *(volatile unsigned long long *)0x12000070 = config[2];
        *(volatile unsigned long long *)0x12000080 = config[3];
        *(volatile unsigned long long *)0x120000c0 = config[4];
    } else {
        *(volatile unsigned long long *)0x12000000 = config[0];
        *(volatile unsigned long long *)0x12000020 = config[1];
        *(volatile unsigned long long *)0x12000090 = config[2];
        *(volatile unsigned long long *)0x120000a0 = config[3];
        *(volatile unsigned long long *)0x120000e0 = config[4];
    }
}
