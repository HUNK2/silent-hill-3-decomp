typedef struct Slot Slot;
typedef void (*Callback)(void *);
typedef struct {
    Slot *slot;
    unsigned id;
    int semaphore;
    unsigned reserved[2];
    void *transfer;
    unsigned reserved2;
    Callback completion;
    void *context;
    void *server;
} Client;

struct Slot {
    unsigned reserved[5];
    Slot *self;
    unsigned id;
    Client *client;
    unsigned command;
    int send_size;
    void *receive;
    int receive_size;
    int notify;
    void *server;
    unsigned tail[2];
};

typedef struct {
    int count, max, init, waiting, attr, option;
} Semaphore;

extern char D_003cb380[];
extern Slot *sif_rpc_alloc_packet(void *);
extern void sif_rpc_free_packet(Slot *);
extern int CreateSema(Semaphore *);
extern int WaitSema(int), DeleteSema(int);
extern int sceSifSendCmd(unsigned, void *, unsigned, void *, void *, int);
extern void sceSifWriteBackDCache(void *, int);

int sceSifCallRpc(Client *client, unsigned command, unsigned mode, void *send, int send_size,
                 void *receive, int receive_size, Callback completion, void *context)
{
    Semaphore info;
    Slot *slot = sif_rpc_alloc_packet(D_003cb380);
    if (!slot)
        return -1;
    {
        volatile Client *state = client;
        volatile Slot *setup = slot;
        void *server;
        unsigned id = setup->id;
        state->context = context;
        state->slot = slot;
        state->id = id;
        state->completion = completion;
        setup->command = command;
        setup->send_size = send_size;
        setup->receive = receive;
        setup->receive_size = receive_size;
        setup->self = slot;
        server = state->server;
        setup->client = client;
        slot->server = server;
    }

    if (!(mode & 2)) {
        if (send == receive)
            sceSifWriteBackDCache(send, send_size < receive_size ? receive_size : send_size);
        else {
            if (send_size > 0)
                sceSifWriteBackDCache(send, send_size);
            if (receive_size > 0)
                sceSifWriteBackDCache(receive, receive_size);
        }
    }

    if (mode & 1) {
        if (!completion)
            slot->notify = 0;
        else
            slot->notify = 1;
        client->semaphore = -1;
        if (sceSifSendCmd(0x8000000au, slot, sizeof(Slot), send, client->transfer, send_size))
            return 0;
        sif_rpc_free_packet(slot);
        return -2;
    }
    info.init = 0;
    info.max = 1;
    client->semaphore = CreateSema(&info);
    if (client->semaphore < 0) {
        sif_rpc_free_packet(slot);
        return -3;
    }
    *(volatile int *)&slot->notify = 1;
    if (!sceSifSendCmd(0x8000000au, slot, sizeof(Slot), send, *(void *volatile *)&client->transfer, send_size)) {
        DeleteSema(client->semaphore);
        sif_rpc_free_packet(slot);
        return -2;
    }
    WaitSema(client->semaphore);
    DeleteSema(client->semaphore);
    return 0;
}



