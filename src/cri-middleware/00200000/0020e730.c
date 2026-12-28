extern volatile int D_01f20900[2];
void svm_set_unlock_callback(int a,int b) { volatile int *p=D_01f20900; p[1]=b; p[0]=a; }
