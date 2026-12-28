/* Global and helper semantics provisional. */
extern int D_00378638; extern void SRD_WaitForExecServer(void);
int *srd_set_dvd_lock_mode(int x) { SRD_WaitForExecServer(); D_00378638=x; return &D_00378638; }
