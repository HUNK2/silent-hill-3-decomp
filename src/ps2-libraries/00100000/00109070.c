extern int SetTLBEntry(int);
int kernel_set_tlb_entry_checked(int x) { if ((unsigned)(x-13)>=35) return -1; return SetTLBEntry(x); }
