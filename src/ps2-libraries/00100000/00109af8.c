int kernel_exec_args_copy_bytes(unsigned char *d,const unsigned char *s,unsigned n) { unsigned i; for(i=0;i<n;i++) *d++=*s++; return 0; }
