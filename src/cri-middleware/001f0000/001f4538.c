typedef struct { char pad[0xbc]; int active; } S; extern void (*D_0036b8d8)(S *);
void adxb_exec_mpeg(S *p) { if (p->active) D_0036b8d8(p); }
