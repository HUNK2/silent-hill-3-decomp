typedef struct { int x,y,z; } Args; extern int Deci2Call(int,Args *);
int f(int x,int y,unsigned short z) { Args args; args.x=x; args.y=y; args.z=z; return Deci2Call(-5,&args); }
