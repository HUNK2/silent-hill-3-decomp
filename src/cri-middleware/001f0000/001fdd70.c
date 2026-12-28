extern char D_003c0ea0[]; extern char D_001fdd58[]; extern char D_00209f10[]; extern void cvfs_set_error_callback(void *,int); extern int cvFsAddDev(void *,void *,int);
int adx_setup_memory_fs(void) { cvfs_set_error_callback(D_001fdd58,0); return cvFsAddDev(D_003c0ea0,D_00209f10,0); }
