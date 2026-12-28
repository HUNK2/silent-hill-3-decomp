extern void sj_lock(void),memset(void *,int,int),sj_unlock(void);
void sj_ring_destroy(unsigned char *p) { sj_lock(); if(p) { memset(p,0,64); *(int *)(p+4)=0; } sj_unlock(); }
