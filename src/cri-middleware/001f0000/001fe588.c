/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Callback return and parameter types need independent confirmation. */
typedef void (*Callback)(void *);
/* Register-based calling conventions are inferred and need review. */
extern int cri_lock_enter(void);
extern int adxrna_set_transfer_switch(int, int);
extern int adxrna_set_play_switch(int, int);
extern int ps2rna_set_stop_flag(int, int);
extern int adxsjd_stop(int);
extern int cri_peak_meter_stop(int);
extern int cri_lock_leave(void);

void adxt_stop_core(int arg0)
{
    int iVar1;

    cri_lock_enter();
    adxrna_set_transfer_switch(*(int *)(arg0 + 0xc),0);
    adxrna_set_play_switch(*(int *)(arg0 + 0xc),0);
    ps2rna_set_stop_flag(*(int *)(arg0 + 0xc),1);
    adxsjd_stop(*(int *)(arg0 + 4));
    if (*(signed char *)(arg0 + 2) == '\x02') {
        if (*(int **)(arg0 + 0x14) == (int *)0x0) {
            iVar1 = *(int *)(arg0 + 0x74);
        }
        else {
            (**(Callback *)(**(int **)(arg0 + 0x14) + 0xc))(*(void **)(arg0 + 0x14));
            iVar1 = *(int *)(arg0 + 0x74);
        }
    }
    else {
        iVar1 = *(int *)(arg0 + 0x74);
    }
    if (iVar1 == 0) {
        *(unsigned char *)(arg0 + 1) = 0;
    }
    else {
        cri_peak_meter_stop(iVar1);
        *(unsigned char *)(arg0 + 1) = 0;
    }
    *(int *)(arg0 + 0x14) = 0;
    cri_lock_leave();
}
