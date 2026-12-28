extern int *D_00349c20; extern void kernel_table_search_copy(void *,void *,int); int get(int i) { int v[4]; kernel_table_search_copy(v,D_00349c20+i,4); return v[0]; }
