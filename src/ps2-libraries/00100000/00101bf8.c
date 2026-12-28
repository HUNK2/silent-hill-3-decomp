typedef struct { int x,y; } Args; extern int Deci2Call(int,Args *);
int deci2_ex_request_send(int x,signed char y) { Args args; args.x=x; args.y=y; return Deci2Call(-7,&args); }
