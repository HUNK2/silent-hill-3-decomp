/* Sets up the RPC layer once: publishes the three packet tables through the EE
   uncached mirror, registers its command handlers, then greets the other side.
   Structure and field names are inferred. */
typedef struct {
    int active;
    void *primary;
    int primary_count, reserved1, reserved2;
    void *secondary;
    int secondary_count;
    void *tertiary;
    int tertiary_count, reserved3;
} Manager;

typedef struct {
    unsigned fields[3], enabled;
} Packet;

typedef void (*Callback)(void *);

extern int D_00349518;
extern Manager D_003cb380;
extern char D_003c9b80[], D_003ca380[], D_003cab80[];
extern void sif_rpc_on_request_end(void *), sif_rpc_on_bind(void *);
extern void sif_rpc_on_call(void *), sif_rpc_on_get_other_data(void *);
extern int DIntr(void);
extern void EIntr(void), sceSifInitCmd(void);
extern void sceSifAddCmdHandler(unsigned, Callback, Manager *);
extern unsigned sceSifGetReg(unsigned);
extern void sceSifSendCmd(unsigned, Packet *, unsigned, int, int, int);
extern int sceSifGetSreg(int);
extern void sceSifSetReg(unsigned, unsigned);

/* Every caller passes a mode of zero, which this version ignores. */
void sceSifInitRpc(int mode)
{
    Packet *packet;

    DIntr();
    if (D_00349518) {
        EIntr();
        return;
    }
    D_00349518 = 1;
    EIntr();
    sceSifInitCmd();
    DIntr();

    D_003cb380.primary = (void *)((unsigned)D_003c9b80 | 0x20000000u);
    D_003cb380.primary_count = 32;
    D_003cb380.reserved1 = 0;
    D_003cb380.reserved2 = 0;
    D_003cb380.secondary = (void *)((unsigned)D_003ca380 | 0x20000000u);
    D_003cb380.secondary_count = 32;
    D_003cb380.tertiary = (void *)((unsigned)D_003cab80 | 0x20000000u);
    D_003cb380.tertiary_count = 32;
    D_003cb380.reserved3 = 0;
    D_003cb380.active = 1;

    sceSifAddCmdHandler(0x80000008u, sif_rpc_on_request_end, &D_003cb380);
    sceSifAddCmdHandler(0x80000009u, sif_rpc_on_bind, &D_003cb380);
    sceSifAddCmdHandler(0x8000000au, sif_rpc_on_call, &D_003cb380);
    sceSifAddCmdHandler(0x8000000cu, sif_rpc_on_get_other_data, &D_003cb380);
    EIntr();
    if (sceSifGetReg(0x80000002u))
        return;

    packet = (Packet *)&D_003c9b80[64];
    packet->enabled = 1;
    sceSifSendCmd(0x80000002u, packet, 16, 0, 0, 0);
    while (!sceSifGetSreg(0)) {
    }
    sceSifSetReg(0x80000002u, 1);
}
