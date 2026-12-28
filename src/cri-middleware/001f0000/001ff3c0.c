extern char D_003c1390[]; extern void cri_error_report(const char *);
void f(unsigned char *p) { if(!p) { cri_error_report(D_003c1390); return; } *(short *)(p+0x60)=0; *(int *)(p+0x64)=0; *(short *)(p+0x68)=0; *(short *)(p+0x6a)=0; }
