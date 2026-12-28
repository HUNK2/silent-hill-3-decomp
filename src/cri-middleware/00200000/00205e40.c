extern char D_003c2b48[]; extern void dvci_call_error_callback(void *,const char *);
typedef struct { int a,b,c,d; } S;
int dvci_tell(S *p) { if (!p) { dvci_call_error_callback(p,D_003c2b48); return 0; } return p->d; }
