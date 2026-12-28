/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern void adxt_trap_entry(void *);
extern int adxsjd_get_loop_start_sample(int);
extern int adxsjd_get_loop_start_byte(int);
extern int adxsjd_get_loop_end_sample(int);
extern int adxsjd_save_loop_state(int);
extern int adxsjd_set_trap_count(int, int);
extern int adxsjd_set_trap_num_samples(int, int);
extern int adxsjd_set_trap_bytes(int, int);
extern int adxsjd_set_sample_position(int, int);
extern void adxsjd_set_trap_callback(int, void (*)(void *), void *);

void adxt_trap_loop_start(int arg0)
{
    int uVar1;
    int iVar2;
    int uVar3;
    int uVar4;

    uVar1 = *(int *)((int)arg0 + 4);
    uVar3 = adxsjd_get_loop_start_sample(uVar1);
    uVar4 = adxsjd_get_loop_start_byte(uVar1);
    iVar2 = adxsjd_get_loop_end_sample(uVar1);
    adxsjd_save_loop_state(uVar1);
    iVar2 = iVar2 - (int)uVar3;
    adxsjd_set_trap_count(uVar1,0);
    *(int *)((int)arg0 + 0x90) = iVar2;
    adxsjd_set_trap_num_samples(uVar1,iVar2);
    adxsjd_set_trap_bytes(uVar1,uVar4);
    adxsjd_set_sample_position(uVar1,uVar3);
    adxsjd_set_trap_callback(uVar1,adxt_trap_entry,(void *)arg0);
}
