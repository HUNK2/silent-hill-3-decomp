extern void *memset(void *,int,unsigned);
typedef struct { int a,b; char rest[28]; } S;
void sj_mem_destroy(S *p) { if(p) { memset(p,0,0x24); p->b=0; } }
