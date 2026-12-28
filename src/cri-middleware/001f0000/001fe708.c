extern char D_003c0fa8[]; extern void cri_error_report(void *); int get(signed char *p) { if(!p) { cri_error_report(D_003c0fa8); return -1; } return p[1]; }
