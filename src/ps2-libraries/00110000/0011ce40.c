char *func(char **p,int n) { char *q=p[2]+(n>>3); if (q>=p[9]) q-=(unsigned int)p[10]; return q; }
