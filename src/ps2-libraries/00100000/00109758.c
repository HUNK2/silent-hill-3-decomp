int kernel_table_search_copy_words(unsigned *d,const unsigned *s,unsigned n) { unsigned i; n>>=2; for(i=0;i<n;i++) *d++=*s++; return 0; }
