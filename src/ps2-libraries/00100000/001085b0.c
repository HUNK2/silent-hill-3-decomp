extern int loadfile_load_buffer_with_result(int,int,int,void *);
int sceSifLoadModuleBuffer(int a,int b,int c) { int local[4]; return loadfile_load_buffer_with_result(a,b,c,local); }
