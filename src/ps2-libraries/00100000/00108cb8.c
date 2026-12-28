extern int sceSifGetReg(int);
int sceSifIsAliveIop(void) { int result=sceSifGetReg(4); result &= 0x10000; return result != 0; }

