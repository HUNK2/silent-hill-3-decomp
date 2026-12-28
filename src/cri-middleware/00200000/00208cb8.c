extern void htci_lookup_file(int,void *);
int htci_is_file_cached(int x) { int v[4]; htci_lookup_file(x,v); return v[1]!=0; }
