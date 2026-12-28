extern char *D_003c99e4,*D_003c99ec;
void sceSifRemoveCmdHandler(int i) { unsigned offset=(unsigned)i*8; if(i<0) i=(int)D_003c99e4; else i=(int)D_003c99ec; offset+=(unsigned)i; *(int *)offset=0; }
