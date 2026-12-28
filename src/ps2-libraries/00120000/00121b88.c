typedef struct {
    unsigned char reserved[0x24];
    void *server;
} Client;

extern Client D_003d3248, D_003d3270;
extern int D_003d3740[16];
extern unsigned char D_003d36c0[];
extern const char D_003bc228[], D_003bc240[], D_003bc268[], D_003bc290[];

extern void sceSifInitRpc(int);
extern int sceSifBindRpc(Client *, unsigned, int);
extern int dbc_print_message(const char *, ...);
extern int kernel_tty_printf(const char *, ...);
/* The fatal handler is not expected to return. */
extern int exit(int);
extern int dbc_get_module_version(void);
extern void sceDbcSetWorkAddr(void *);

int sceDbcInit(void)
{
    int version, major;
    int bound;
    int i; /* Retry delay counter, then the table index. */

    sceSifInitRpc(0);
    for (;;) {
        bound = sceSifBindRpc(&D_003d3248, 0x80000900u, 0);
        if (bound < 0) {
            dbc_print_message(D_003bc228);
            bound = exit(-1);
        } else {
            bound = (int)D_003d3248.server;
        }
        if (bound)
            break;
        i = 0x10000;
        while (i-- != 0) {
        }
    }
    if (!bound)
        return 0;
    for (;;) {
        bound = sceSifBindRpc(&D_003d3270, 0x8000091bu, 0);
        if (bound < 0) {
            dbc_print_message(D_003bc228);
            bound = exit(-1);
        } else {
            bound = (int)D_003d3270.server;
        }
        if (bound)
            break;
        i = 0x10000;
        while (i-- != 0) {
        }
    }
    if (!bound)
        return 0;
    version = dbc_get_module_version();
    major = version >> 8;
    if (major != 2) {
        kernel_tty_printf(D_003bc240);
        kernel_tty_printf(D_003bc268, 2, 0, major, version & 255);
        return 0;
    }
    for (i = 15; i >= 0; --i)
        D_003d3740[i] = 0;
    dbc_print_message(D_003bc290, D_003d36c0);
    sceDbcSetWorkAddr(D_003d36c0);
    return 1;
}
