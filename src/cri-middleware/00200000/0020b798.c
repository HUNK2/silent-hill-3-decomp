typedef struct O O; typedef struct { char pad[0x24]; int (*f)(O *,int); } V; struct O { V *v; }; typedef struct { char pad[8]; O *obj; } N; typedef struct { char pad[8]; N *node; } S;
int ps2rna_get_num_samples(S *p) { O *o=p->node->obj; int r=o->v->f(o,0); int d=(int)(0x4000u-(unsigned)r); return (d+(int)((unsigned)d>>31))>>1; }
