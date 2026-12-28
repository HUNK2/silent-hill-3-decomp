typedef struct Slot Slot;
typedef struct {
    Slot *slot;
    unsigned id;
    int semaphore;
    unsigned unknown0, flags, unknown1[4];
    void *server;
} Client;

struct Slot {
    unsigned unknown[5];
    Slot *self;
    unsigned id;
    Client *client;
    unsigned service;
    unsigned first, second, tail[5];
};

typedef struct {
    int count, max, init, waiting, attr, option;
} Semaphore;

extern char D_003cb380[];
extern Slot *sif_rpc_alloc_packet(void *);
extern void sif_rpc_free_packet(Slot *);
extern int CreateSema(Semaphore *);
extern int WaitSema(int), DeleteSema(int);
extern int sceSifSendCmd(unsigned, void *, unsigned, int, int, int);

int sceSifGetOtherData(Client *client, unsigned service, unsigned first, unsigned second, unsigned mode)
{
    Slot *slot;
    Semaphore info;
    slot = sif_rpc_alloc_packet(D_003cb380);
    if (!slot)
        return -1;
    client->slot = slot;
    client->id = slot->id;
    slot->service = service;
    slot->first = first;
    slot->second = second;
    slot->self = slot;
    slot->client = client;
    if (!(mode & 1)) {
        info.init = 0;
        info.max = 1;
        client->semaphore = CreateSema(&info);
        if (client->semaphore < 0) {
            sif_rpc_free_packet(slot);
            return -3;
        }
        if (!sceSifSendCmd(0x8000000cu, slot, sizeof(Slot), 0, 0, 0)) {
            sif_rpc_free_packet(slot);
            DeleteSema(client->semaphore);
            return -2;
        }
        WaitSema(client->semaphore);
        DeleteSema(client->semaphore);
    } else {
        client->semaphore = -1;
        if (!sceSifSendCmd(0x8000000cu, slot, sizeof(Slot), 0, 0, 0)) {
            sif_rpc_free_packet(slot);
            return -2;
        }
    }
    return 0;
}

