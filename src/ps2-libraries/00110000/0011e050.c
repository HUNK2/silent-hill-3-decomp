typedef struct { char pad[0x94]; int x,y,z; } Inner; typedef struct { char pad[0x40]; Inner *inner; } S;
int sceMpegGetDecodeMode(S *p,int *a,int *b,int *c) { Inner *q=p->inner; int r; *a=q->x; *b=q->y; r=q->z; *c=r; return r; }
