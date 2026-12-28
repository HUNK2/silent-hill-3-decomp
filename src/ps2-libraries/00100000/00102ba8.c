extern int D_003c9b00[];
int sceSifSetSreg(unsigned i,int x) { i*=4; i+=(unsigned)D_003c9b00; return *(int *)i=x; }
