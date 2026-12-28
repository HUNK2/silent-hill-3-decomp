/* Request field semantics are provisional. */
typedef struct { int a,b,c,d; } S; extern int softfloat_pack_float(S *);
int softfloat_make_float(int a,int b,int c,int d) { S s; s.a=a; s.b=b; s.c=c; s.d=d; return softfloat_pack_float(&s); }
