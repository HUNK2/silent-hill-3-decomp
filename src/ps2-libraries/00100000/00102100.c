/* Initialize the registered SDK client and its uncached command buffers. */
typedef struct {
    unsigned short reserved, flags, id;
    unsigned char command, version;
    unsigned result;
} Header;
typedef struct {
    volatile int handle;
    volatile int flags[3]; /* Shared with the callback; roles unknown. */
    Header *command;
    unsigned char *buffer;
    int state;
} Client;
typedef void (*Callback)(int, int, void *);
extern Client D_003c95d0;
extern Header D_003c9600;
extern unsigned char D_003c9740[];
extern void tty_handle_deci2_event(int, int, void *);
extern int FlushCache(int);
extern int sceDeci2Open(unsigned short, void *, Callback);
extern int tty_init_input_queue(int);

int tty_open(void)
{
    Client *client = &D_003c95d0;
    Header *command;
    FlushCache(0);
    client->handle = sceDeci2Open(0x210, client, tty_handle_deci2_event);
    if (client->handle < 0)
        return 0;
    client->flags[2] = 0;
    client->flags[0] = 0;
    client->flags[1] = 0;
    client->buffer = (unsigned char *)((unsigned)D_003c9740 | 0x20000000u);
    command = client->command = (Header *)((unsigned)&D_003c9600 | 0x20000000u);
    command->id = 0x210;
    command->command = 0x45;
    command->version = 0x48;
    command->flags = 0;
    command->result = 0;
    client->state = tty_init_input_queue(0x100);
    return 1;
}
