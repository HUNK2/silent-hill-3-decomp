typedef struct { void (*f)(int); int arg; } Entry; extern Entry D_01f208c0[];
void f(int i) { if(D_01f208c0[i].f) D_01f208c0[i].f(D_01f208c0[i].arg); }
