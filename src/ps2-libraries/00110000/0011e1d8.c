/* Field meanings and alignment are provisional. */
void mpeg_set_default_pts_gap(unsigned char *p,long long x) { volatile unsigned char *q=*(unsigned char **)(p+0x40); *(volatile long long *)(q+0x78)=x; *(volatile int *)(q+0x70)=1; }
