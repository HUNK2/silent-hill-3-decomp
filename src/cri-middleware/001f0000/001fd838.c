typedef struct { char pad[24]; int a,b; } S;
int adxstm_get_reload_sizes(S *p,int *x,int *y) { *x=p->b; *y=p->a; return 1; }
