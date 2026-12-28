int *kernel_find_word_in_range(int *p,int *end,int value) { while(*p != value && p<end) ++p; return p<end?p:0; }
