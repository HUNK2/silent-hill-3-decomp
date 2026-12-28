extern char D_003c35f0[]; extern void mfci_call_error_callback(int,void *);
int mfci_get_stat(unsigned char *p) { if(!p) { mfci_call_error_callback(0,D_003c35f0); return 0; } return *(signed char *)(p+1); }
