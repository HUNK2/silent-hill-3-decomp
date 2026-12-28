typedef void (*Callback)(void *);
typedef void (*Handler)(void);
extern int D_0036f0d0, D_0036f0d8, D_0036f0dc;
extern volatile int D_0036f0b8[], D_0036f0e0[];
extern unsigned char D_0036f0f0[];
extern void cri_lock_init(void), cri_lock_enter(void), cri_lock_leave(void);
extern void sj_uni_init(void), sj_ring_init(void), sj_mem_init(void);
extern void cri_error_init(void), adxstm_init(void), adxsjd_init(void);
extern void adxf_init(void), adxrna_init(void);
extern void lsc_init(void), svm_init(void);
extern void adxrna_set_error_callback(Callback, void *), lsc_set_error_callback(Callback, void *);
extern void adxt_on_rna_error(void *), adxt_on_lsc_error(void *);
extern void adxt_run_lsc_server(void), adxt_run_all_servers(void);
extern void adxt_run_decode_server(void), adxt_run_adxf_server(void);
extern void memset(void *, int, unsigned);
extern int adxm_is_initialized(void);
extern int SVM_SetCbSvr(int, Handler, void *);
extern void SVM_SetCbSvrId(int, int, Handler, void *);

void adxt_init(void)
{
    int users = D_0036f0d0;
    (void)D_0036f0b8[0];
    if (!users) {
        cri_lock_init();
        cri_lock_enter();
        sj_uni_init();
        sj_ring_init();
        sj_mem_init();
        cri_error_init();
        adxstm_init();
        adxsjd_init();
        adxf_init();
        adxrna_init();
        lsc_init();
        svm_init();
        adxrna_set_error_callback(adxt_on_rna_error, 0);
        lsc_set_error_callback(adxt_on_lsc_error, 0);
        memset(D_0036f0f0, 0, 0xac0);
        if (adxm_is_initialized() == 1 && D_0036f0dc == 1) {
            SVM_SetCbSvrId(2, 1, adxt_run_decode_server, 0);
            SVM_SetCbSvrId(2, 3, adxt_run_adxf_server, 0);
            D_0036f0d8 = SVM_SetCbSvr(4, adxt_run_lsc_server, 0);
        } else {
            D_0036f0d8 = SVM_SetCbSvr(4, adxt_run_all_servers, 0);
        }
        D_0036f0e0[0] = 0;
        cri_lock_leave();
    }
    ++D_0036f0d0;
}


