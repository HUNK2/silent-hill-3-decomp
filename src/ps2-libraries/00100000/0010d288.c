extern long long strtol(int,int,int);
int atoi(int x) { return (int)strtol(x,0,10); }
