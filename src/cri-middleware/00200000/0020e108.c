typedef struct { void (*fn)(int); int arg; } Callback; extern Callback D_01f20900;
void f(void) { if(D_01f20900.fn) D_01f20900.fn(D_01f20900.arg); }
