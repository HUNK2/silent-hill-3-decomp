/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int adxb_get_decode_state(int);
extern int adxsjd_start_decode(int);
extern int adxb_exec_handle(int);
extern int adxsjd_commit_output(int);
extern int adxsjd_update_progress(int);

void adxsjd_exec_decode(int arg0)
{
    int iVar1;
    int lVar2;

    iVar1 = *(int *)((int)arg0 + 4);
    lVar2 = adxb_get_decode_state(iVar1);
    if (lVar2 == 0) {
        adxsjd_start_decode(arg0);
    }
    adxb_exec_handle(iVar1);
    lVar2 = adxb_get_decode_state(iVar1);
    if (lVar2 == 3) {
        adxsjd_commit_output(arg0);
    }
    if ((*(short *)(iVar1 + 0x98) != 10) && (*(short *)(iVar1 + 0x98) != 0x14)) {
        return;
    }
    adxsjd_update_progress(arg0);
}
