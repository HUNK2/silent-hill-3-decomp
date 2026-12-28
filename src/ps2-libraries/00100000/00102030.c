typedef struct {
    unsigned reserved;
    volatile unsigned ready;
    const char *data;
} Input;

typedef struct {
    char reserved[0x18];
    Input *input;
} Client;

extern Client D_003c95d0;
extern void tty_queue_advance_read(Input *);

int tty_read_line(char *out, int capacity)
{
    int i;
    for (i = 0; i < capacity; ++i) {
        char *destination = out + i;
        while (!D_003c95d0.input->ready) {
        }
        *destination = *D_003c95d0.input->data;
        tty_queue_advance_read(D_003c95d0.input);
        if (*destination == '\n' || *destination == '\r')
            return i + 1;
    }
    return i;
}






