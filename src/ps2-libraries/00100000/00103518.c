void func(unsigned int *p) { unsigned int x=p[4]; p[6]=0; p[4]=x & ~1u; }
