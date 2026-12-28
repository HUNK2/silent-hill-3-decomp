typedef struct { char pad[0x88]; unsigned a,b; } S;
unsigned adxb_add_default_output(S *p,int unused,unsigned n) { unsigned b=p->b,a=p->a; b+=n; a+=n; p->b=b; p->a=a; return b; }
