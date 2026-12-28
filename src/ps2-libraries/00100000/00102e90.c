typedef struct { char pad[20]; int a,b; } S; extern S D_003c99d8;
int sceSifSetCmdBuffer(int a,int b) { S *p=&D_003c99d8; int old=p->a; p->b=b; p->a=a; return old; }
