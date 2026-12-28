extern char D_003c1488[]; extern void cri_error_report(void *);
int ADXT_IsReadyPlayStart(unsigned char *p) { if(!p) { cri_error_report(D_003c1488); return -1; } return *(signed char *)(p+0x71); }
