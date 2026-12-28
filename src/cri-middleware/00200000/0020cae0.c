int sj_ring_get_transfer_total(unsigned p,unsigned i,unsigned j) { i*=2; i+=j; i*=4; i+=p; return *(int *)(i+0x28); }
