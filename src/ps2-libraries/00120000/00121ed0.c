/* The first 64 bytes of the device state hold sixteen integer entries. */
typedef union {
    unsigned char bytes[64];
    int entry[16];
} Status;
typedef struct {
    int index;
    int result;
    unsigned char reserved[0x3f8];
} RpcBuffer;

extern Status D_003d36c0[2];
extern Status D_003d3740;
extern RpcBuffer D_003d32c0;
extern unsigned char D_003d3248[];
extern const char D_003bc308[];
extern void SyncDCache(void *, void *);
extern int DIntr(void);
extern int EIntr(void);
extern int sceSifCallRpc(void *, unsigned, int, void *, int, void *, int,
                        void (*)(void *), void *);
extern int dbc_print_message(const char *, ...);

int sceDbcGetDepNumber(int index)
{
    RpcBuffer *buffer;
    int result;
    SyncDCache(D_003d36c0, D_003d36c0 + 2);
    DIntr();
    D_003d3740 = D_003d36c0[0];
    EIntr();
    if (D_003d3740.entry[index] == 1) {
        buffer = &D_003d32c0;
        D_003d32c0.index = index;
        if (sceSifCallRpc(D_003d3248, 0x80000903u, 0,
                        buffer, 0x400, buffer, 0x400, 0, 0) < 0) {
            dbc_print_message(D_003bc308);
            result = 0;
        } else {
            result = buffer->result;
        }
    } else {
        result = -12;
    }
    return result;
}




