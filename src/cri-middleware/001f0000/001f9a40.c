extern char D_003c0450[]; extern void cri_error_report(void *); int get(signed char *p) { if(!p) { cri_error_report(D_003c0450); return -3; } return p[1]; }
