/* Mode and result meanings are provisional. */
extern signed char D_003785f9;
extern int srd_is_dvd_busy(void);
extern int srd_is_host_busy(void);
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
