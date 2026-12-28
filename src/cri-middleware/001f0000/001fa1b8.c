/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0036f0d0[];
extern unsigned char D_00378e7c[];
extern int D_0036f0d8;
extern void adxrna_finish(void);
extern void adxf_finish(void);
extern void adxstm_finish(void);
extern void lsc_finish(void);
extern void cri_lock_enter(void);
extern void SVM_DelCbSvr(int, int);
extern void svm_finish(void);
extern void adxsjd_finish(void);
extern void cri_error_finish(void);
extern void sj_mem_finish(void);
extern void sj_ring_finish(void);
extern void sj_uni_finish(void);
extern void cri_lock_leave(void);

void adxt_finish(void)
{
    (*(int *)(D_0036f0d0)) = (*(int *)(D_0036f0d0)) + -1;
    if ((*(int *)(D_0036f0d0)) == 0) {
        (*(int *)(D_00378e7c)) = 0;
        adxrna_finish();
        adxf_finish();
        adxstm_finish();
        lsc_finish();
        cri_lock_enter();
        SVM_DelCbSvr(2,1);
        SVM_DelCbSvr(2,3);
        SVM_DelCbSvr(4,D_0036f0d8);
        svm_finish();
        adxsjd_finish();
        cri_error_finish();
        sj_mem_finish();
        sj_ring_finish();
        sj_uni_finish();
        cri_lock_leave();
        (*(int *)(D_00378e7c)) = 1;
    }
}
