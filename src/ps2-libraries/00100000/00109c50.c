/* Signatures provisional. */ extern int kernel_init_tlb(int); int kernel_prepare_exec(int x) { return kernel_init_tlb(x); }
