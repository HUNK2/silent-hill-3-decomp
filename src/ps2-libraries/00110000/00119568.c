/* Volatile MMIO register. */
void mpeg_ipu_set_mpeg1(unsigned x) { volatile unsigned *p=(volatile unsigned *)0x10002010; *p=(*p & ~0x800000u)|(x<<23); }
