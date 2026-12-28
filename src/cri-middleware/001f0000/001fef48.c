extern char D_003c11a8[]; extern void cri_error_report(void *);
int ADXT_GetOutVol(unsigned char *p) { int r; if(!p) { cri_error_report(D_003c11a8); r=0; } else r=*(short *)(p+0x40); return r; }
