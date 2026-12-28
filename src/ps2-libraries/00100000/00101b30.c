typedef struct { int x,y; } Args; extern int Deci2Call(int,Args *);
int f(int x,signed char y) { Args args; args.x=x; args.y=y; return Deci2Call(3,&args); }
