unsigned long long *func(unsigned long long **p,unsigned int x,unsigned long long y) { unsigned long long *q=*p; *q++=y; *q++=x; *p=q; return q; }
