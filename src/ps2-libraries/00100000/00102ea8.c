/* Global structure semantics provisional. */
extern int D_003c99d8[];
int sceSifSetSysCmdBuffer(int a,int b) { int old=D_003c99d8[3]; D_003c99d8[4]=b; D_003c99d8[3]=a; return old; }
