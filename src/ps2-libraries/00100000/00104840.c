typedef struct { unsigned char value[4]; } WireWord;
typedef union { WireWord bytes; unsigned word; } NativeWord;
typedef struct {
    char reserved[36];
    void *server;
} Client;
typedef struct { unsigned word[4]; } Slot;
typedef void (*Handler)(int, const void *);

/* The same pair FUN_00104778 swaps when a handler is installed. */
typedef struct {
    void *handler;
    unsigned context;
} Registration;

extern Client D_003ccb00;
extern Registration D_003ccb80;
extern unsigned D_003ccb40[];
extern unsigned D_003495a4, D_003495a8;
extern int D_003495b0;
extern WireWord D_003ccb28, D_003cc040[2];
extern char D_003cc080[];
extern char *D_003cb3c0[2];
extern Slot D_003cc900[32];

extern int sceSifInitRpc(int);
extern int DIntr(void);
extern void EIntr(void);
extern void fileio_on_reply(int, const void *), fileio_on_event(int, const void *);
extern void sceSifAddCmdHandler(unsigned, Handler, void *);
extern int sceSifBindRpc(Client *, unsigned, unsigned);
extern void fileio_init_semaphores(void);
extern int WaitSema(int), SignalSema(int);
extern int sceSifCallRpc(Client *, int, int, void *, int, void *, int, int, int);

int sceFsInit(void)
{
    int oldState;
    Slot *slot;
    NativeWord version;
    int spins;
    Registration *registration = &D_003ccb80;

    sceSifInitRpc(0);
    registration->handler = 0;
    registration->context = 0;
    oldState = DIntr();
    sceSifAddCmdHandler(0x80000011, fileio_on_reply, D_003ccb40);
    sceSifAddCmdHandler(0x80000013, fileio_on_event, registration);
    if (oldState) {
        EIntr();
    }

    for (;;) {
        if (sceSifBindRpc(&D_003ccb00, 0x80000001u, 0) < 0) {
            return -1;
        }
        if (D_003ccb00.server) {
            break;
        }
        /* Short delay before asking the IOP again. */
        spins = 0x00100000;
        while (spins-- != 0) {
        }
    }

    fileio_init_semaphores();
    WaitSema(D_003495b0);
    for (slot = D_003cc900; slot < D_003cc900 + 32; ++slot) {
        slot->word[1] = 0;
    }
    SignalSema(D_003495b0);
    D_003cb3c0[0] = D_003cc080;
    D_003cb3c0[1] = D_003cc080 + 0x440;
    if (sceSifCallRpc(&D_003ccb00, 0xff, 0, D_003cb3c0, 8, D_003cc040, 8, 0, 0) < 0) {
        return -65537;
    }

    D_003ccb28 = *(const WireWord *)((unsigned)D_003cc040 | 0x20000000u);
    version.bytes = *(const WireWord *)((unsigned)&D_003cc040[1] | 0x20000000u);
    D_003495a8 = version.word == 2;
    D_003495a4 = 1;
    return 0;
}
