extern char D_003c14e8[]; extern void cri_error_report(void *);
int ADXT_GetStatPause(unsigned char *p) { if(!p) { cri_error_report(D_003c14e8); return 0; } return *(signed char *)(p+0x72); }
