typedef struct { char pad[0x42]; short data[1]; } S; extern char D_003c1148[]; extern void cri_error_report(const char *);
int ADXT_GetOutPan(S *p,int i) { if (!p) { cri_error_report(D_003c1148); return 0; } return p->data[i]; }
