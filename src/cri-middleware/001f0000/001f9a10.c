extern char D_003c0420[]; extern void cri_error_report(void *); int get(unsigned char *p) { if(!p) { cri_error_report(D_003c0420); return -3; } return *(int *)(p+0x20); }
