/* Keep initialization stores ordered before the slot publishes its self pointer. */
typedef struct Slot Slot;
struct Slot {
    unsigned buffer[3];
    short flags, descriptor;
    unsigned counters[3];
    Slot *bufferOwner;
    int (*read)(Slot *, void *, unsigned);
    int (*write)(Slot *, const void *, unsigned);
    int (*seek)(Slot *, int, int);
    void (*close)(Slot *);
    unsigned char data[0x24];
    void *runtime;
};
extern int __sread(Slot *, void *, unsigned);
extern int __swrite(Slot *, const void *, unsigned);
extern int __sseek(Slot *, int, int);
extern void __sclose(Slot *);

void libc_std_file_init(volatile Slot *slot, int flags, int descriptor, void *runtime)
{
    slot->runtime = runtime;
    slot->flags = flags;
    slot->descriptor = descriptor;
    slot->read = __sread;
    slot->write = __swrite;
    slot->seek = __sseek;
    slot->close = __sclose;
    slot->buffer[0] = 0;
    slot->buffer[1] = 0;
    slot->buffer[2] = 0;
    slot->counters[0] = 0;
    slot->counters[1] = 0;
    slot->counters[2] = 0;
    slot->bufferOwner = (Slot *)slot;
}
