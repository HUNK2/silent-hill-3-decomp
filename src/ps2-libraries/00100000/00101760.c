/* The queue holds 512 two-byte requests: an operation and a thread id.
   Names are inferred from the calls made for each operation. */
typedef struct {
    unsigned char operation, argument;
} Entry;
typedef struct {
    unsigned read, write;
    Entry entries[512];
} Ring;

extern int D_003c9050;
extern char D_003baf00[];
extern int WaitSema(int);
extern int WakeupThread(unsigned), RotateThreadReadyQueue(unsigned), SuspendThread(unsigned);
extern int kprintf(const char *, ...);

void kernel_thread_request_server(Ring *ring)
{
    /* Byte views of the two fields, both indexed by the entry's byte offset. */
    const unsigned char *operations = &ring->entries[0].operation;
    const unsigned char *arguments = &ring->entries[0].argument;

    for (;;) {
        unsigned index, offset;

        WaitSema(D_003c9050);
        index = ring->read & 511;
        ring->read = index + 1;
        offset = index * 2;
        switch (operations[offset]) {
        case 0:
            WakeupThread(arguments[offset]);
            break;
        case 1:
            RotateThreadReadyQueue(arguments[offset]);
            break;
        case 2:
            SuspendThread(arguments[offset]);
            break;
        default:
            kprintf(D_003baf00);
            break;
        }
    }
}
