unsigned int *func(unsigned int **p, unsigned int x) { unsigned int *q=*p; *q=x; q++; *p=q; return q; }
