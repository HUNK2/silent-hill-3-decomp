extern char D_003c1420[]; extern void cri_error_report(void *);
int ADXT_GetInputSj(unsigned char *p) { if(!p) { cri_error_report(D_003c1420); return 0; } return *(int *)(p+0x14); }
