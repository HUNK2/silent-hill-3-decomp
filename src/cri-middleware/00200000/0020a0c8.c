extern void mfci_get_adr_size(int,void *);
int mfci_get_file_size(int x) { int v[4]; mfci_get_adr_size(x,v); return v[0]; }
