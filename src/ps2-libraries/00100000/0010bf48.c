extern int D_0034c680; extern int sceMcOpen(int,int,int,int);
int sceMcMkdir(int a,int b,int c) { int r=sceMcOpen(a,b,c,0x40); if (!r) D_0034c680=11; return r; }
