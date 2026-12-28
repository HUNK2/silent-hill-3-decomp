extern void memset(void *,int,int);
void sj_uni_destroy(unsigned char *p) { if(p) { memset(p,0,48); p[4]=0; } }
