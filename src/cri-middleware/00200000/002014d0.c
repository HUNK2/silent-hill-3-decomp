typedef struct { int pad[3]; int busy; int pad2; int state; int a, b, c, d; } State;
int adxdec_entry_stereo(State *p, int a, int b, int c, int d) {
 if (p->busy == 0) { p->a=a; p->b=b; p->state=2; p->c=c; p->d=d; return 1; }
 return 0;
}
