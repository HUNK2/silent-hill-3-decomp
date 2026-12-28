/* Initialize the shared table for its first user and increment its reference count. */
typedef struct { unsigned int opaque[4]; } Guard;
extern volatile int D_0037ab50;
extern volatile int D_0037ab68;
extern unsigned char D_0037ab70[];
extern void lsc_lock(Guard *);
extern void lsc_unlock(Guard *);
extern void *memset(void *, int, unsigned int);
extern void lsc_init_stub(void);
extern void lsc_set_error_callback(int, int);

void lsc_init(void)
{
    Guard guard;
    int users;
    (void)D_0037ab50;
    lsc_lock(&guard);
    users = D_0037ab68;
    if (!users) {
        memset(D_0037ab70, 0, 0x2380);
        lsc_init_stub();
        lsc_set_error_callback(0, 0);
        users = D_0037ab68;
    }
    D_0037ab68 = users + 1;
    lsc_unlock(&guard);
}

