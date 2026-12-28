typedef struct { unsigned short length; char reserved[10]; char bytes[320]; } Packet;
typedef struct { int size, written, read; char *cursor; } Ring;
/* The event handler and its caller share these fields; names are inferred. */
typedef struct {
    int handle;
    volatile int pending;
    volatile unsigned read;
    volatile int busy;
    char *out;
    Packet *packet;
    Ring *ring;
} Client;

extern int sceDeci2ExRecv(int, void *, unsigned short);
extern int sceDeci2ExSend(int, void *, unsigned short);
extern void tty_queue_advance_write(Ring *);
extern void kprintf(const char *, ...);
extern const char D_003baf28[], D_003baf50[], D_003baf68[], D_003baf80[];

void tty_handle_deci2_event(int code, int count, Client *client)
{
    int sent;
    Packet *packet;

    switch (code) {
    case 1:
    case 2:
        if (count) {
            if (client->read + count > 320)
                kprintf(D_003baf28);
            {
                unsigned offset = client->read;
                count = sceDeci2ExRecv(client->handle, (char *)client->packet + offset, count);
            }
            if (count < 0)
                kprintf(D_003baf50);
            client->read += count;
        } else {
            packet = client->packet;
            for (count = 12; count < packet->length; count++) {
                *client->ring->cursor = ((char *)client->packet)[count];
                tty_queue_advance_write(client->ring);
            }
            client->read = 0;
        }
        break;
    case 3:
        sent = sceDeci2ExSend(client->handle, client->out, client->pending);
        if (sent < 0) {
            kprintf(D_003baf68, sent);
            client->busy = 0;
        } else {
            client->out += sent;
            client->pending -= sent;
        }
        break;
    case 4:
        if (client->pending)
            kprintf(D_003baf80, client->pending);
        client->busy = 0;
        break;
    }
}
