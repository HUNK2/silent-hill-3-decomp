extern void adxdec_clear_done(int); void f(int *p) { if(p[1]==3) { adxdec_clear_done(p[2]); p[35]=0; p[1]=0; } }
