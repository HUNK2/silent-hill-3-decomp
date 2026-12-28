/* RPC setup record and server registration fields are provisional. */
typedef struct { unsigned int words[8]; } RpcQueue;
typedef unsigned int *(*Handler)(unsigned int, unsigned int *, unsigned int);

extern int D_00378e74;
extern volatile int D_00378e78;
extern unsigned int D_003792f8[], D_00379340[];
extern int GetThreadId(void);
extern void sceSifSetRpcQueue(RpcQueue *, int);
extern void sceSifRegisterRpc(unsigned int *, int, Handler, unsigned int *, unsigned int *, unsigned int *, RpcQueue *);
extern void sceSifRpcLoop(RpcQueue *);
extern unsigned int *dtx_rpc_handle_request(unsigned int, unsigned int *, unsigned int);

int dtx_rpc_server_thread(void)
{
    RpcQueue queue, otherQueue;
    sceSifSetRpcQueue(&queue, GetThreadId());
    sceSifSetRpcQueue(&otherQueue, GetThreadId());
    sceSifRegisterRpc(D_003792f8, D_00378e74, dtx_rpc_handle_request, D_00379340, 0, 0, &queue);
    D_00378e78 = 1;
    sceSifRpcLoop(&queue);
    return 0;
}
