typedef struct { int *cur; int x,y; int *last; } S;
void sceVif1PkCloseDirectCode(volatile S *p) { int *cur=p->cur; int *last=p->last; unsigned v=(unsigned)(cur-1); p->last=0; v-= (unsigned)last; *last += (unsigned)((int)v>>2)>>2; }
