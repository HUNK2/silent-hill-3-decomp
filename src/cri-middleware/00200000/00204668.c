/* Mode and result meanings are provisional. */
extern signed char D_003785f9;
extern int srd_is_dvd_busy(void);
extern int srd_is_host_busy(void);
/* SH3_CONTEXT 0x00204618 */
int srd_get_read_status(void) {
    int mode = D_003785f9;
    if (mode == 1) {
        return srd_is_dvd_busy() << 1;
    }
    if (mode == 2) {
        return srd_is_host_busy();
    }
    return 0;
}

/* Diagnostic strings identify the status fields; the shared object layout is provisional. */
typedef struct {
    signed char active, device, state;
} SrdStatus;

extern volatile int D_00378634, D_0037864c;
extern SrdStatus D_003785f8;
extern const char D_003c2648[], D_003c2658[], D_003c2678[], D_003c2698[];
extern const char D_003c26b8[], D_003c26d8[], D_003c26f8[];
extern int debug_printf(const char *, ...);

int srd_print_info(void)
{
    debug_printf(D_003c2648);
    debug_printf(D_003c2658, D_00378634);
    debug_printf(D_003c2678, D_0037864c);
    debug_printf(D_003c2698, D_003785f8.state);
    if (D_003785f8.device == 1)
        debug_printf(D_003c26b8);
    if (D_003785f8.device == 2)
        debug_printf(D_003c26d8);
    debug_printf(D_003c26f8, srd_get_read_status());
    return 0;
}
