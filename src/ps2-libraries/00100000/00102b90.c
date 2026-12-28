extern int D_003c9b00[];
int sceSifGetSreg(unsigned i) { i*=4; i+=(unsigned)D_003c9b00; return *(int *)i; }
