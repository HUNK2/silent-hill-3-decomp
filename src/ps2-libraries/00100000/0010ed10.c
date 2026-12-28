/* Initialize the three embedded standard I/O slots and their list header. */
typedef struct { unsigned char storage[0x58]; } Slot;
typedef struct Block {
    struct Block *next;
    int count;
    Slot *entries;
} Block;
typedef struct Runtime {
    unsigned char header[0x38];
    int initialized;
    int (*cleanup)(struct Runtime *);
    unsigned char other[0x198];
    Block block;
    Slot slots[3];
} Runtime;
extern int _cleanup_r(Runtime *);
extern void libc_std_file_init(Slot *, short, short, Runtime *);

void __sinit(Runtime *runtime)
{
    runtime->cleanup = _cleanup_r;
    runtime->initialized = 1;
    libc_std_file_init(&runtime->slots[0], 4, 0, runtime);
    libc_std_file_init(&runtime->slots[1], 9, 1, runtime);
    libc_std_file_init(&runtime->slots[2], 10, 2, runtime);
    runtime->block.next = 0;
    runtime->block.entries = &runtime->slots[0];
    runtime->block.count = 3;
}
