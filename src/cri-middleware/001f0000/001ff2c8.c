typedef struct {
    signed char active;
    char data[0xab];
} Entry;

extern volatile int D_003781cc;
extern Entry D_0036f0f0[16];

extern void cri_lock_enter(void);
extern void adxsjd_exec_server(void);
extern void ADXT_ExecHndl(Entry *);
extern void adxrna_exec_server(void);
extern void cri_lock_leave(void);

void adxt_exec_server(void)
{
    Entry *end, *entry;
    int active;
    if (D_003781cc)
        return;
    cri_lock_enter();
    D_003781cc = 1;
    active = 1;
    adxsjd_exec_server();
    D_003781cc = 2;
    entry = D_0036f0f0;
    end = entry + 16;
    do {
        if (entry->active == active)
            ADXT_ExecHndl(entry);
        ++entry;
    } while ((int)entry < (int)end);
    D_003781cc = 3;
    adxrna_exec_server();
    D_003781cc = 0;
    return cri_lock_leave();
}
