extern int D_0036f0b0;

extern void cri_lock_enter(void);
extern void cri_lock_leave(void);
extern void adxstm_exec_server(void);
extern void cvfs_exec_server(void);
extern void srd_exec_server(void);
extern void adxf_update_all_handles(void);

void adxf_exec_server(void)
{
    cri_lock_enter();
    if (D_0036f0b0 != 0) {
        cri_lock_leave();
        return;
    }
    cri_lock_leave();
    D_0036f0b0 = 1;
    adxstm_exec_server();
    D_0036f0b0 = 2;
    cvfs_exec_server();
    D_0036f0b0 = 3;
    srd_exec_server();
    D_0036f0b0 = 4;
    cvfs_exec_server();
    D_0036f0b0 = 5;
    adxstm_exec_server();
    D_0036f0b0 = 6;
    adxf_update_all_handles();
    D_0036f0b0 = 0;
}
