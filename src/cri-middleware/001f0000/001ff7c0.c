extern char D_003c1518[]; extern void cri_error_report(void *); extern int adxsjd_get_decoded_samples(int);
int ADXT_GetDecNumSmpl(int *p) { if(!p) { cri_error_report(D_003c1518); return -1; } return adxsjd_get_decoded_samples(p[1]); }
