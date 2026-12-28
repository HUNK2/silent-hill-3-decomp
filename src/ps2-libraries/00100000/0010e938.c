/* Run exit callbacks in reverse registration order, clean up, and terminate. */
typedef void (*Handler)(void);
typedef struct ExitBlock {
    struct ExitBlock *next;
    int count;
    Handler handlers[32];
} ExitBlock;
typedef struct Runtime {
    unsigned char header[0x3c];
    int (*cleanup)(struct Runtime *);
    unsigned char data[0x108];
    ExitBlock *exitBlocks;
} Runtime;
extern Runtime *D_0034c978;
extern void libc_exit_with_zero(int);

void exit(int status)
{
    ExitBlock *block = D_0034c978->exitBlocks;
    while (block != 0) {
        int remaining = block->count;
        while (--remaining >= 0)
            block->handlers[remaining]();
        block = block->next;
    }
    if (D_0034c978->cleanup)
        D_0034c978->cleanup(D_0034c978);
    libc_exit_with_zero(status);
}
