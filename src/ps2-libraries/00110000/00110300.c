int func(int x,int *p,unsigned char *s,int n) { int tmp; int *q=p?p:&tmp; if (!s) return 0; if (!n) return -1; *q=*s; return *s!=0; }
