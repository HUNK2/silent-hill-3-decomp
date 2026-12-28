struct S { int a; int b; char pad[64]; long long c; }; int func(int x, struct S *p) { p->c = 0; p->b = 8192; return 0; }
