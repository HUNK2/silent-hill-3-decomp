extern int adx_calc_coefficients(int,int,short *,short *); int f(unsigned char *p,int a,int b) { return adx_calc_coefficients(b,a,(short *)(p+0x30),(short *)(p+0x32)); }
