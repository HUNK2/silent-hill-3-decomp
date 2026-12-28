extern char D_003c3278[]; extern void lsc_report_error(const char *,...);
void f(signed char *p) { if(!p) { lsc_report_error(D_003c3278); return; } if(!p[1]) { *(int *)(p+0x1c)=0; *(int *)(p+0x20)=0; *(int *)(p+0x24)=0; } }
