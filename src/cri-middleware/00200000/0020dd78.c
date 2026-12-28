/* Transfer initialization and reference count. Callback argument types are provisional. */
typedef struct Transfer Transfer;
typedef void Callback(void *);
extern int D_00386ebc, D_00387154;
extern unsigned char D_00387158[0x8d0];
extern void *D_00386ec0, *D_00386ec4, *D_00386ec8;
extern Transfer *D_00387150;
extern const char D_003c3d10[], D_003c3d40[];
extern Callback sjx_receive_data, sjx_make_send_data;
extern void *memset(void *, int, unsigned int), *sceSifAllocIopHeap(unsigned int);
extern void DTX_Init(void), debug_printf(const char *, ...);
extern Transfer *DTX_Create(unsigned int, void *, void *, int);
extern void dtx_set_receive_callback(Transfer *, Callback *, void *), dtx_set_send_callback(Transfer *, Callback *, void *);
extern void dtx_call_server(int, void *, int, int, int);

void SJX_Init(void)
{
    if (D_00386ebc == 0) {
        memset(D_00387158, 0, sizeof(D_00387158));
        DTX_Init();
        D_00387154 = 0x880;
        D_00386ec0 = (void *)(((unsigned int)D_00387158 + 64) & ~63u);
        if (D_00386ec4 == 0) {
            D_00386ec4 = sceSifAllocIopHeap(0x8d0);
            if (D_00386ec4 == 0) {
                debug_printf(D_003c3d10);
                for (;;) {
                }
            }
        }
        D_00386ec8 = (void *)(((unsigned int)D_00386ec4 + 64) & ~63u);
        D_00387150 = DTX_Create(0, D_00386ec0, D_00386ec8, D_00387154);
        if (D_00387150 == 0) {
            debug_printf(D_003c3d40);
            for (;;) {
            }
        }
        dtx_set_receive_callback(D_00387150, sjx_receive_data, 0);
        dtx_set_send_callback(D_00387150, sjx_make_send_data, 0);
        dtx_call_server(3, 0, 0, 0, 0);
    }
    ++D_00386ebc;
}

