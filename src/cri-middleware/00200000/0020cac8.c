void sj_ring_set_transfer_total(unsigned p,unsigned i,unsigned j,int x) { i*=2; i+=j; i*=4; i+=p; *(int *)(i+0x28)=x; }
