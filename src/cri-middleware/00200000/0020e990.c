typedef struct { int value; } E; extern unsigned char D_00387a30[];
int svm_get_exec_count(unsigned i) { unsigned idx=i; E *a=(E *)D_00387a30; E *p; i=i<5; p=a+idx; if(!i) return 0; return p->value; }
