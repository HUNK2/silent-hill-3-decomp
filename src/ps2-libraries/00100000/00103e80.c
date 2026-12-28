/* Remove an entry from a client-owned RPC list. */
typedef struct Client {
    unsigned words[14];
    struct Client *next;
} Client;
typedef struct { unsigned words[2]; Client *head; } RpcState;
extern int DIntr(void), EIntr(void);

Client *sceSifRemoveRpc(Client *client, RpcState *state)
{
    Client *previous;
    DIntr();
    previous = state->head;
    if (previous == client)
        state->head = client->next;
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
