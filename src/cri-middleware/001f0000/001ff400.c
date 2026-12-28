extern char D_003c13c0[]; extern void cri_error_report(void *);
int ADXT_GetLpCnt(unsigned char *p) { if(!p) { cri_error_report(D_003c13c0); return -1; } return *(int *)(p+0x4c); }
