typedef struct { char pad[0x40]; char *entries; } S;
int sceMpegAddCallback(S *p,int i,int a,int b) { char *base=p->entries,*q=base+12; i*=8; base+=i; q+=i; *(int *)(base+16)=b; { int old=*(int *)q; *(int *)q=a; return old; } }

