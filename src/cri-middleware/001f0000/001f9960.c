extern char D_003c0390[]; extern void cri_error_report(void *);
int ADXF_GetFsizeSct(unsigned char *p) { int r; if(!p) { cri_error_report(D_003c0390); r=-3; } else r=*(int *)(p+12); return r; }
