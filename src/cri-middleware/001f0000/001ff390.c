extern char D_003c1360[]; extern void cri_error_report(void *);
int ADXT_GetErrCode(unsigned char *p) { if(!p) { cri_error_report(D_003c1360); return -1; } return *(short *)(p+0x60); }
