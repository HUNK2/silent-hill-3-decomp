extern void *memset(void *,int,int); void *f(unsigned char *p) { *(int *)(p+12)=0; return memset(p+0x28,0,8); }
