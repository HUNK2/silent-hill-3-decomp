unsigned sceDmaPutStallAddr(unsigned x) { volatile unsigned *p=(volatile unsigned *)0x1000e060; unsigned old=*p; *p=x; return old; }
