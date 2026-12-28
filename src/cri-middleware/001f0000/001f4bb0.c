extern void adxdec_destroy(int),memset(void *,int,int);
void adxb_destroy(unsigned char *p) { if(p) { adxdec_destroy(*(int *)(p+8)); memset(p,0,200); *(short *)p=0; } }
