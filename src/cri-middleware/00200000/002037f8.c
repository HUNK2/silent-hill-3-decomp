extern volatile int D_00378630; extern char D_003785f8[]; extern void *memset(void *,int,unsigned);
void *srd_clear_object(void) { (void)D_00378630; return memset(D_003785f8,0,56); }
