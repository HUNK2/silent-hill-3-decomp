extern int mpeg_dispatch_callback(int,void *);
int mpeg_call_no_data_callback(int x) { int v[8]; v[0]=1; return mpeg_dispatch_callback(x,v); }
