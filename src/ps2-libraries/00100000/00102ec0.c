extern char *D_003c99e4,*D_003c99ec;
void sceSifAddCmdHandler(int i,int a,int b) { unsigned offset=(unsigned)i*8; int *p; if(i<0) i=(int)D_003c99e4; else i=(int)D_003c99ec; offset+=(unsigned)i; p=(int *)offset; p[0]=a; p[1]=b; }
