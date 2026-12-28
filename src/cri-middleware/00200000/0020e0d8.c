typedef struct { void (*fn)(int); int arg; } Callback; extern Callback D_01f208f8;
void f(void) { if(D_01f208f8.fn) D_01f208f8.fn(D_01f208f8.arg); }
