/* Command buffer word roles and callback types are provisional. */
typedef void (*Handler)(void *, unsigned int *, unsigned int);

extern Handler D_00379440[64];
extern void *D_00379540[64];
extern void sj_lock(void), sj_unlock(void);
extern unsigned int DTX_Create(unsigned int, unsigned int, unsigned int, unsigned int);
extern void dtx_destroy(void *);

unsigned int *dtx_rpc_handle_request(unsigned int command, unsigned int *words, unsigned int bytes)
{
    unsigned int index;
    Handler handler;
    sj_lock();
    switch (command) {
    case 0:
    case 1:
        break;
    case 2:
        words[0] = DTX_Create(words[0], words[1], words[2], words[3]);
        break;
    case 3:
        dtx_destroy((void *)words[0]);
        break;
    default:
        index = command - 0x400;
        if (index < 64) {
            handler = D_00379440[index];
            if (handler != 0)
                handler(D_00379540[index], words, bytes / 4);
        }
        break;
    }
    sj_unlock();
    return words;
}
