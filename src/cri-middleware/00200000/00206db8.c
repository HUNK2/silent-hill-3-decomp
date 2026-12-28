extern void dvci_lookup_file(int,void *);
int dvci_is_file_cached(int x) { int v[12]; dvci_lookup_file(x,v); return v[0]!=0; }
