extern char D_003c03c0[]; extern void cri_error_report(void *); int get(unsigned char *p) { if(!p) { cri_error_report(D_003c03c0); return -3; } return *(int *)(p+0x10); }
