/* The head lives in the RPC state. Return the slot preceding the removed entry. */
typedef struct Client {
    unsigned words[5];
    struct Client *next;
} Client;
typedef struct { unsigned char data[0x28]; Client *head; } RpcState;
extern RpcState D_003cb380;
extern int DIntr(void), EIntr(void);

Client *sceSifRemoveRpcQueue(Client *client)
{
    Client *previous;
    DIntr();
    previous = D_003cb380.head;
    if (previous == client)
        D_003cb380.head = client->next;
    else {
        while (previous != 0) {
            if (previous->next == client) {
                previous->next = client->next;
                break;
            }
            previous = previous->next;
        }
    }
    EIntr();
    return previous;
}
