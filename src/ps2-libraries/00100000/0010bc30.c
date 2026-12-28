extern int D_0034c684; extern int DeleteSema(int);
int mc_delete_semaphore(void) { int result=1; int v=D_0034c684; if(v>=0) { result=DeleteSema(v); D_0034c684=-1; result=1; } return result; }
